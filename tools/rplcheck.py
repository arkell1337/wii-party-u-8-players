#!/usr/bin/env python3
"""rplcheck.py <original> <patched>: checks a patched RPX/RPL against what the console's loader needs (Cemu is more forgiving)"""
import struct,sys,zlib
sys.path.insert(0,__file__.rsplit('/',1)[0]); import rplpatch
def info(p):
    m=rplpatch.Mod(p); f=[s for s in m.S if s[0][1]==0x80000004][0]; return m,struct.unpack('>24I',bytes(f[1][:96]))
o,fo=info(sys.argv[1]); m,fi=info(sys.argv[2]); bad=0
def ck(c,t):
    global bad; bad+=not c; print(' ok ' if c else 'FAIL',t)
raw=open(sys.argv[2],'rb').read(); sh=struct.unpack('>I',raw[32:36])[0]
ck(len(o.S)==len(m.S),'section count unchanged')
for k,s in enumerate(m.S):
    h=s[0]; n=h[5]
    if h[4] and h[4]+h[5]>len(raw): ck(0,f'section {k} {s[3]} inside the file')
size=lambda s:len(s[1]) if s[0][1]!=8 else s[0][5]
text=[s for s in m.S if s[0][2]&4 and s[0][1]==1]; data=[s for s in m.S if s[0][2]&2 and not s[0][2]&4 and s[0][1] in(1,8) and 0x10000000<=s[0][3]<0xc0000000]
end=lambda L:max(s[0][3]+size(s) for s in L); beg=lambda L:min(s[0][3] for s in L)
print('   text %x (info %x)  data %x (info %x)  original text %x data %x'%(end(text)-beg(text),fi[1],end(data)-beg(data),fi[3],fo[1],fo[3]))
ck(fi[1]>=end(text)-beg(text),'text size in file info covers .text'); ck(fi[3]>=end(data)-beg(data),'data size in file info covers data and bss')
ck(fi[1]-(end(text)-beg(text))>=fo[1]-(end([s for s in o.S if s[0][2]&4 and s[0][1]==1])-beg([s for s in o.S if s[0][2]&4 and s[0][1]==1]))-64,'spare text room not smaller than in the original')
srt=sorted(data,key=lambda s:s[0][3]); ck(all(a[0][3]+size(a)<=b[0][3] for a,b in zip(srt,srt[1:])),'data sections do not overlap')
nsym=len(m.sym); T=m.text; t0,t1=T[0][3],T[0][3]+len(T[1]); seen=set(); types={}; r=bytes(m.rel[1])
okr=dup=far=0; S={s[2]:s for s in m.S}
for a,i,ad in struct.iter_unpack('>IIi',r):
    k,ty=i>>8,i&255; types[ty]=types.get(ty,0)+1; okr+=not(t0<=a<t1 and k<nsym and (0<m.sym[k][4]<0xff00 or (k,ty)==(0,0) or i==0 or m.sym[k][4]==0)); dup+=a in seen; seen.add(a)
    if ty==10 and 0<m.sym[k][4]<0xff00 and S[m.sym[k][4]][0][1]!=0x80000002: far+=abs(m.sym[k][1]+ad-a)>=0x2000000
base=sum(1 for a,i,ad in struct.iter_unpack('>IIi',bytes(o.rel[1])) if o.sym[i>>8][4]==0); mine=sum(1 for a,i,ad in struct.iter_unpack('>IIi',r) if m.sym[i>>8][4]==0); ck(base==mine,'empty relocations as in the original (%d)'%base)
ck(okr==0,'%d relocations inside .text with valid symbols'%(len(r)//12)); ck(dup==0,'no address relocated twice'); ck(far==0,'branches in reach'); ck(set(types)<={1,4,5,6,10,11,26,68,78},'relocation types %s'%types)
crc=[s for s in m.S if s[0][1]==0x80000003][0]; ck(all(struct.unpack('>I',crc[1][4*k:4*k+4])[0]==(0 if s is crc or not s[1] else zlib.crc32(bytes(s[1]))&0xffffffff) for k,s in enumerate(m.S)),'checksums')
sys.exit(bad>0)
