#!/usr/bin/env python3
"""rplpatch.py in.rpx out.rpx [patch.o]
Appends the code of a relocatable PowerPC object to an RPX/RPL and hooks functions.
In the C source:  a function  hook_<sym>  replaces game function <sym>;
                  extern      orig_<sym>  calls the original (first instruction is moved to a trampoline)."""
import struct,sys,zlib
def rd(p):
    d=open(p,'rb').read(); shoff,=struct.unpack('>I',d[0x20:0x24]); n,sx=struct.unpack('>HH',d[0x30:0x34]); S=[]
    for i in range(n):
        h=list(struct.unpack('>10I',d[shoff+i*40:shoff+i*40+40])); b=b''
        if h[4] and h[1]!=8:
            b=d[h[4]:h[4]+h[5]]
            if h[2]&0x08000000: b=zlib.decompress(b[4:])
        S.append([h,bytearray(b),i])
    st=S[sx][1]
    for s in S: s.append(cstr(st,s[0][0]) if st else '')
    order=sorted((s for s in S if s[0][4]),key=lambda s:s[0][4])
    return bytearray(d[:0x34]),shoff,S,[s[2] for s in order]
def cstr(b,o): return bytes(b[o:b.index(0,o)]).decode('latin1')
def wr(p,hdr,shoff,S,order):
    n=len(S); 
    for s in S:                                   # CRC table
        if s[0][1]==0x80000003:
            s[1][:]=b''.join(struct.pack('>I',0 if (t is s or not t[1]) else zlib.crc32(bytes(t[1]))&0xffffffff) for t in S)
    out=bytearray(hdr); out+=b'\0'*(shoff-len(out)); out+=b'\0'*(n*40); out+=b'\0'*(-len(out)%64)
    for i in order:
        h,b=S[i][0],bytes(S[i][1]); raw=b
        if h[2]&0x08000000: raw=struct.pack('>I',len(b))+zlib.compress(b,6)
        h[4]=len(out); h[5]=len(raw); out+=raw; out+=b'\0'*(-len(out)%64)
    for i in range(n): out[shoff+i*40:shoff+i*40+40]=struct.pack('>10I',*S[i][0])
    open(p,'wb').write(out)
class Mod:
    def __init__(s,p):
        s.hdr,s.shoff,s.S,s.order=rd(p); s.by={x[3]:x for x in s.S if x[3]}
        st=[x for x in s.S if x[0][1]==2][0]; names=s.S[st[0][6]][1]; b=st[1]; s.sym=[]
        for o in range(0,len(b),16):
            a,v,z,i,_,sh=struct.unpack('>IIIBBH',b[o:o+16]); s.sym.append((cstr(names,a),v,z,i,sh))
        s.name={}
        for k,(n,v,z,i,sh) in enumerate(s.sym):
            if n and sh and sh<0xff00: s.name.setdefault(n,k)
        s.t0=len(s.by['.text'][1]); s.b0=s.by['.bss'][0][5] if '.bss' in s.by else 0; s.text=s.by['.text']; s.rel=s.by['.rela.text']; s.newrel=[]; s.drop=set(); s.relset={a:(i,ad) for a,i,ad in struct.iter_unpack('>IIi',bytes(s.rel[1]))}
    def anchor(s,sec):                            # an existing symbol living in section sec, for new relocations
        return next(k for k,x in enumerate(s.sym) if x[4]==sec and x[0])
    def poke(s,a,w):
        o=a-s.text[0][3]; s.text[1][o:o+4]=struct.pack('>I',w); s.drop.add(a); s.drop.add(a+2)
def br(src,dst,lk=0):
    d=dst-src; assert -0x2000000<=d<0x2000000; return 0x48000000|(d&0x3fffffc)|lk
def patch(m,obj,verbose=True):
    ohdr,_,O,_=rd(obj); tx=m.text; bss=m.by['.bss']; place={}
    rels={}
    for a,i,ad in struct.iter_unpack('>IIi',bytes(m.rel[1])): rels[a]=(i,ad)
    for s in O:                                   # code and constants go to the end of .text, zero data to the end of .bss
        h=s[0]
        if h[1]==1 and h[2]&2 and len(s[1]):
            assert not (h[2]&1) or s[3].startswith('.data.rel.ro'), 'initialised writable data not supported: '+s[3]
            tx[1].extend(b'\0'*(-len(tx[1])%max(16,h[8]))); place[s[2]]=(tx[2],tx[0][3]+len(tx[1])); tx[1].extend(s[1])
        elif h[1]==8 and h[5]:
            z=(bss[0][5]+31)&~31; place[s[2]]=(bss[2],bss[0][3]+z); bss[0][5]=z+h[5]
    st=[x for x in O if x[0][1]==2][0]; nm=O[st[0][6]][1]; osym=[]
    for a,v,z,i,_,sh in struct.iter_unpack('>IIIBBH',bytes(st[1])): osym.append((cstr(nm,a),v,sh))
    tramp={}
    def orig(n):
        if n not in tramp:
            a=m.sym[m.name[n]][1]; o=a-tx[0][3]; w,=struct.unpack('>I',tx[1][o:o+4])
            assert a not in rels and a+2 not in rels and w>>26 not in (16,18), 'cannot move first instruction of '+n
            tx[1].extend(b'\0'*(-len(tx[1])%16)); t=tx[0][3]+len(tx[1]); tx[1].extend(struct.pack('>II',w,br(t+4,a+4))); tramp[n]=t
        return tramp[n]
    def resolve(k):                               # -> section index, address, symbol index
        n,v,sh=osym[k]
        if sh and sh<0xff00: sec,base=place[sh]; return sec,base+v,None
        if n.startswith('orig_'): return tx[2],orig(n[5:]),None
        if n not in m.name: raise SystemExit('undefined symbol: '+n)
        g=m.sym[m.name[n]]; return g[4],g[1],m.name[n]
    for s in O:
        if s[0][1]!=4 or s[0][7] not in place: continue
        base=place[s[0][7]][1]
        for off,info,ad in struct.iter_unpack('>IIi',bytes(s[1])):
            t=info&255; sec,adr,gi=resolve(info>>8); p=base+off; o=p-tx[0][3]; tgt=adr+ad
            imp=m.S[sec][0][1]==0x80000002
            if t in(10,18) and not imp: w,=struct.unpack('>I',tx[1][o:o+4]); tx[1][o:o+4]=struct.pack('>I',br(p,tgt,w&1)); continue
            if t==26 and not imp: tx[1][o:o+4]=struct.pack('>I',(tgt-p)&0xffffffff); continue
            if t in(10,18): t=10; w,=struct.unpack('>I',tx[1][o:o+4]); tx[1][o:o+4]=struct.pack('>I',w&~0x3fffffc)
            elif t==1: tx[1][o:o+4]=struct.pack('>I',tgt)
            elif t in(4,5,6): v={4:tgt,5:tgt>>16,6:(tgt+0x8000)>>16}[t]; tx[1][o:o+2]=struct.pack('>H',v&0xffff)
            else: raise SystemExit('relocation type %d'%t)
            if gi is None: gi=m.anchor(sec)
            m.newrel.append((p,gi<<8|t,tgt-m.sym[gi][1]))
    for n,v,sh in osym:
        if n.startswith('hook_') and '.' not in n and sh:       # not function-local statics (hook_f.b)
            g=n[5:]; orig_a=m.sym[m.name[g]][1]; new=place[sh][1]+v; orig(g) if ('orig_'+g) in [x[0] for x in osym] else None
            m.poke(orig_a,br(orig_a,new)); verbose and print('hook %-60s %08x -> %08x'%(g[:60],orig_a,new))
    return {n:(place[sh][0],place[sh][1]+v) for n,v,sh in osym if n and sh and sh<0xff00 and sh in place}
def edits(m,path,osymaddr):
    """edit file lines:  imm <addr> <old> <new>   change a 16-bit immediate, checked against the old value
                    tab <addr> <symbol>      point an existing lis/addi relocation at a table from the patch object"""
    n=0; tx=m.text
    for l in open(path):
        f=l.split('#')[0].split()
        if not f: continue
        a=int(f[1],16); o=a-tx[0][3]
        if f[0]=='imm':
            old,new=int(f[2],16)&0xffff,int(f[3],16)&0xffff; cur,=struct.unpack('>H',tx[1][o+2:o+4])
            assert cur==old and new<0x8000 or new>=0xff00,'imm mismatch at %08x: have %x want %x'%(a,cur,old)
            assert cur==old,'imm mismatch at %08x: have %x want %x'%(a,cur,old)
            assert a+2 not in m.relset,'immediate at %08x is relocated'%a
            tx[1][o+2:o+4]=struct.pack('>H',new)
        elif f[0]=='tab':
            sec,t=osymaddr[f[2]]; r=m.relset[a+2]; ty=r[0]&255; v={4:t,6:(t+0x8000)>>16}[ty]
            tx[1][o+2:o+4]=struct.pack('>H',v&0xffff); m.drop.add(a+2); k=m.anchor(sec); m.newrel.append((a+2,k<<8|ty,t-m.sym[k][1]))
        elif f[0]=='op':                                     # op <addr> <old word> <new word>: replace one instruction
            cur,=struct.unpack('>I',tx[1][o:o+4]); assert cur==int(f[2],16),'op mismatch at %08x: have %08x'%(a,cur)
            assert a not in m.relset and a+2 not in m.relset; tx[1][o:o+4]=struct.pack('>I',int(f[3],16))
        elif f[0]=='call':                                   # call <addr> <old word> <symbol>: replace one instruction by a call into the patch object
            cur,=struct.unpack('>I',tx[1][o:o+4])
            if f[2]=='-': assert cur>>26==18 and cur&3==1,'no call at %08x: have %08x'%(a,cur); m.drop.add(a)     # '-' = whatever is called there
            else: assert cur==int(f[2],16),'call mismatch at %08x: have %08x'%(a,cur); assert a not in m.relset
            assert a+2 not in m.relset; d=osymaddr[f[3]][1]-a; tx[1][o:o+4]=struct.pack('>I',0x48000001|(d&0x3fffffc))
        else: raise SystemExit('bad line '+l)
        n+=1
    print('applied',n,'checked edits from',path)
def finish(m):
    r=m.rel[1]; keep=bytearray()
    if m.drop or m.newrel:
        for o in range(0,len(r),12):
            if struct.unpack('>I',r[o:o+4])[0] not in m.drop: keep+=r[o:o+12]
        for x in m.newrel: keep+=struct.pack('>IIi',*x)
        m.rel[1][:]=keep
    for s in m.S:                                 # RPL file info: grow text/data sizes
        if s[0][1]==0x80000004:
            v=list(struct.unpack('>3I',s[1][4:16])); 
            b=m.by['.bss'][0]                # keep the room the original has left over (the loader puts call stubs there)
            v[0]+=(len(m.text[1])-m.t0+v[1]-1)&~(v[1]-1); v[2]+=(b[5]-m.b0+0xff)&~0xff; s[1][4:16]=struct.pack('>3I',*v)
if __name__=='__main__':
    m=Mod(sys.argv[1]); 
    a={}
    for o in sys.argv[3:]:
        if o.endswith('.edit'): edits(m,o,a)
        else: a.update(patch(m,o))
    finish(m); wr(sys.argv[2],m.hdr,m.shoff,m.S,m.order); print('wrote',sys.argv[2])
