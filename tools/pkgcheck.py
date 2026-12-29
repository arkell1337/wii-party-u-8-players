#!/usr/bin/env python3
"""pkgcheck.py <package> <game dump> <otp common key hex on stdin>: checks an update package against what the console needs"""
import hashlib,os,re,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).parent)); from wupfst import *
P,G=Path(sys.argv[1]),Path(sys.argv[2]); common=bytes.fromhex(sys.stdin.read().strip()); bad=0
def ck(c,t):
    global bad; bad+=not c; print(' ok ' if c else 'FAIL',t)
tm=Tmd((P/'title.tmd').read_bytes()); key=title_key((P/'title.tik').read_bytes(),common); upd=tm.d[0x18c:0x194].hex(); game='00050000'+upd[8:]
ck(upd[:8]=='0005000e','title is an update (%s v%d)'%(upd,int.from_bytes(tm.d[0x1dc:0x1de],'big'))); ck(tm.ok(),'hashes in title.tmd')
plain={}; sizes=hashes=True
for i in range(tm.n):
    cid,ix,ty,sz,h=tm.cont(i); f=P/('%08X.app'%cid); f=f if f.exists() else P/('%08x.app'%cid); sizes&=f.stat().st_size==sz
    if ty&2: hashes&=hashlib.sha1((P/('%08X.h3'%cid)).read_bytes()).digest()==h
    else: d=aes(key,struct.pack('>H',ix)+bytes(14),f.read_bytes()); hashes&=hashlib.sha1(d).digest()==h; plain[ix]=d
ck(sizes,'sizes of all %d parts'%tm.n); ck(hashes,'hashes of all parts')
heads,root=parse(plain[0]); ck(len(heads)==tm.n,'file table lists all parts'); u=dict(root.walk()); b=dict(parse((G/'code/title.fst').read_bytes())[1].walk())
pos=len(plain[0])//0x8000+1; first=struct.unpack('>I',heads[1][:4])[0]; ck(first==pos,'first part starts behind the table')
def data(p): k=u[p]; return plain[k.cont][k.off*32:k.off*32+k.size] if k.cont in plain else None
L={p for p,k in u.items() if k.type&LINK}; LD={p for p in L if u[p].type&DIR}; bc=[p for p in b if p.startswith('/content')]
ver=int.from_bytes(tm.d[0x1dc:0x1de],'big'); ck([tm.cont(i)[0] for i in range(tm.n)]==[ver<<12|i for i in range(tm.n)],'part numbers belong to this version (else the console keeps parts of the installed one)')
ck(is_sorted(root),'names in the order of the installer'); ck({f.name for f in P.iterdir()}=={'title.tmd','title.tik','title.cert'}|{'%08X.app'%tm.cont(i)[0] for i in range(tm.n)}|{'%08X.h3'%tm.cont(i)[0] for i in range(tm.n) if tm.cont(i)[2]&2},'no missing or foreign files')
ck(bool(L),'%d links (%d folders)'%(len(L),len(LD)))
ck(all(p in u or any(p.startswith(d+'/') for d in LD) for p in bc),'all %d game files and folders are included or linked'%len(bc))
ck(all(p in b and (b[p].type&DIR)==(u[p].type&DIR) and not u[p].kids and (p in LD or (u[p].off==0 and u[p].size==b[p].size)) for p in L),'links match the game')
ck(all((G/p[1:]).stat().st_size==b[p].size for p in bc if not b[p].type&DIR),'game file sizes as in the dump')
ck(all(0<k.cont<tm.n for p,k in u.items() if p.count('/')>1),'parts of all entries exist')
own=[p for p in u if p.startswith('/content') and not u[p].type]; ck(not [p for p in own if p in b],'%d own files, none replaces a game file'%len(own))
flags=u['/content'].flags; ck(all(k.flags==flags==0x400 for p,k in u.items() if p.startswith('/content')),'access flags of the content folder')
ow={struct.unpack('>QI',heads[k.cont][8:20]) for p,k in u.items() if p.startswith('/content')}; ck(ow=={(int(game,16),int(upd[10:14],16))},'content belongs to the game: %s'%[(hex(a),hex(c)) for a,c in ow])
app,cos=data('/code/app.xml'),data('/code/cos.xml'); mk=u['/meta/meta.xml']
tid=lambda t:re.search(rb'<title_id[^>]*>([0-9A-Fa-f]+)',t).group(1).decode().lower()
ck(tid(app)==upd,'app.xml has the ID of the update')
# meta.xml lies in a part with hash blocks: 0x400 hashes (IV 0) + 0xfc00 data (IV = its H0 hash) per 0x10000
def hashed(k):
    cid=tm.cont(k.cont)[0]; raw=(P/('%08X.app'%cid)).read_bytes(); o=b''
    for n in range(0,len(raw),0x10000):
        h=aes(key,struct.pack('>H',k.cont)+bytes(14),raw[n:n+0x400]); s=20*(n//0x10000%16); iv=bytearray(h[s:s+16])
        if n//0x10000%16==0: iv[1]^=k.cont
        o+=aes(key,bytes(h[s:s+16]),raw[n+0x400:n+0x10000])
    return o[k.off*32:k.off*32+k.size]
m=hashed(mk) if tm.cont(mk.cont)[2]&2 else data('/meta/meta.xml'); ck(b'<menu' in m or b'</menu>' in m,'meta.xml readable')
ck(tid(m)==game,'meta.xml has the ID of the game (otherwise 160-0101: save data refused)')
sys.exit(bad>0)
