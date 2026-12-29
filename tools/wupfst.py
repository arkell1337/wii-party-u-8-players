"""File table (FST) and title.tmd helpers for Wii U packages.
An update has to list EVERY file of the game's content folder: files it brings itself, and all others as links ("not in this package", type 0x80,
offset 0, size as in the game). A folder without any own file is one link (0x81) without children. The console finds only listed files:
without the links the game stops with 150-3033 (kernel.bin not found). Checked against five official updates."""
import functools,hashlib,struct
from cryptography.hazmat.primitives.ciphers import Cipher,algorithms,modes
DIR,LINK=1,0x80
def aes(key,iv,data,enc=False):
    c=Cipher(algorithms.AES(key),modes.CBC(iv)); c=c.encryptor() if enc else c.decryptor(); return c.update(data)+c.finalize()
def title_key(tik,common): return aes(common,tik[0x1dc:0x1e4]+bytes(8),tik[0x1bf:0x1cf])
class Node:
    def __init__(s,name,type,off=0,size=0,flags=0,cont=0): s.name,s.type,s.off,s.size,s.flags,s.cont,s.kids=name,type,off,size,flags,cont,[]
    def kid(s,n): return next((k for k in s.kids if k.name.lower()==n.lower()),None)
    def walk(s,p=''):
        for k in s.kids: yield p+'/'+k.name,k; yield from k.walk(p+'/'+k.name)
def parse(d):
    """-> (content headers, root node)"""
    assert d[:4]==b'FST\0','not a file table'; c=struct.unpack('>I',d[8:12])[0]; o=32+32*c; n=struct.unpack('>I',d[o+8:o+12])[0]; T=o+16*n
    E=[struct.unpack('>IIIHH',d[o+16*i:o+16*i+16]) for i in range(n)]; root=Node('',DIR,0,0,E[0][3],E[0][4]); st=[(root,n)]
    for i,(tn,a,b,fl,ci) in enumerate(E[1:],1):
        while i>=st[-1][1]: st.pop()
        p=T+(tn&0xffffff); k=Node(d[p:d.index(b'\0',p)].decode(),tn>>24,a,b,fl,ci); st[-1][0].kids.append(k)
        if k.type&DIR: st.append((k,b))
    return [d[32+32*i:64+32*i] for i in range(c)],root
def build(heads,root):
    E=[]; names=bytearray(b'\0')
    def add(k,parent):
        i=len(E); E.append(None); o=0
        if k.name: o=len(names); names.extend(k.name.encode()+b'\0')
        if k.type&DIR:
            for x in k.kids: add(x,i)
            E[i]=(k.type<<24|o,parent,len(E),k.flags,k.cont)
        else: E[i]=(k.type<<24|o,k.off,k.size,k.flags,k.cont)
    add(root,0); body=b''.join(struct.pack('>IIIHH',*e) for e in E)+bytes(names)
    size=(32+32*len(heads)+len(body)+0x7fff)&~0x7fff; heads=[bytearray(h) for h in heads]; shift=size//0x8000+1-struct.unpack('>I',heads[1][:4])[0]
    for h in heads[1:]: h[:4]=struct.pack('>I',struct.unpack('>I',h[:4])[0]+shift)      # contents start behind the table
    return (b'FST\0'+struct.pack('>II',32,len(heads))+bytes(20)+b''.join(heads)+body).ljust(size,b'\0')
# sort order of the installer when it compares the old and the new table (case-insensitive, _ and digits before letters, ' and - count only on a tie)
ORDER=bytes.fromhex('000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f2223242526272820292a2b3c2c212d2e4142434445464748494a2f303d3e3f31324c4e50525456585a5c5e60626466686a6c6e70727476787a7c7e3340343536374c4e50525456585a5c5e60626466686a6c6e70727476787a7c7e38393a3b')
def name_cmp(a,b):
    a,b=a.encode(),b.encode(); i=j=tie=0
    while i<len(a) and j<len(b):
        x,y=a[i],b[j]
        if ORDER[x]==ORDER[y]: i+=1; j+=1; continue
        if x not in b"'-" and y not in b"'-": return ORDER[x]-ORDER[y]
        tie=tie or ORDER[x]-ORDER[y]; i+=x in b"'-"; j+=y in b"'-"
    return (i<len(a))-(j<len(b)) or tie or len(a)-len(b)
def sort_tree(k):
    k.kids.sort(key=functools.cmp_to_key(lambda x,y:name_cmp(x.name,y.name)))
    for x in k.kids: sort_tree(x)
def is_sorted(k): return all(name_cmp(x.name,y.name)<0 for x,y in zip(k.kids,k.kids[1:])) and all(map(is_sorted,k.kids))
def renumber(folder,tm,version):
    """New part numbers for every version. With the homebrew signature patches the console compares only the number of a part, not its checksum
    (the compare function at 05054d6c always answers "equal"): a part with an old number is taken from the installed version, even if it changed."""
    for i in range(tm.n):
        old=tm.cont(i)[0]; new=version<<12|i; tm.d[0xb04+48*i:0xb08+48*i]=struct.pack('>I',new)
        for x in ('app','h3'):
            f=folder/('%08X.%s'%(old,x))
            if f.exists(): f.rename(folder/('%08X.%s'%(new,x)))
    tm.rehash()
def add_links(own,base):
    """own/base: 'content' folder nodes. Everything only the game has becomes a link."""
    def go(o,b):
        for k in b.kids:
            m=o.kid(k.name)
            if m is None: o.kids.append(Node(k.name,LINK|(k.type&DIR),0,0 if k.type&DIR else k.size,own.flags,own.cont))
            elif k.type&DIR: assert m.type&DIR,k.name; go(m,k)
    go(own,base)
class Tmd:
    def __init__(s,d): s.d=bytearray(d); s.n=struct.unpack('>H',d[0x1de:0x1e0])[0]
    def cont(s,i): e=s.d[0xb04+48*i:0xb34+48*i]; return struct.unpack('>IHHQ',e[:16])+(bytes(e[16:36]),)
    def set0(s,plain):
        s.d[0xb04+8:0xb04+16]=struct.pack('>Q',len(plain)); s.d[0xb04+16:0xb04+36]=hashlib.sha1(plain).digest(); s.rehash()
    def groups(s):
        for i in range(64):
            a,c=struct.unpack('>HH',s.d[0x204+36*i:0x208+36*i])
            if c: yield 0x208+36*i,hashlib.sha256(s.d[0xb04+48*a:0xb04+48*(a+c)]).digest()
    def rehash(s):
        for p,h in s.groups(): s.d[p:p+32]=h
        s.d[0x1e4:0x204]=hashlib.sha256(s.d[0x204:0xb04]).digest()
    def ok(s): return all(s.d[p:p+32]==h for p,h in s.groups()) and s.d[0x1e4:0x204]==hashlib.sha256(s.d[0x204:0xb04]).digest()
