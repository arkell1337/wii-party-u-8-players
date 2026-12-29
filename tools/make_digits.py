#!/usr/bin/env python3
"""make_digits.py <game dump> <digits.h>: the digit 8 for the menu's "1 to 4 players" pictures, as the 100 blocks that replace the 4 (made from the game's own 3 and its mirror image)."""
import sys,struct,numpy as np
from pac import pac,get; from sarc import sarc; from flim import *
C=sys.argv[1]+'/content/common/bin/menu.eupt.bin'
b=open(C,'rb').read(); d=get(b,[e for e in pac(b) if e[0].endswith('pictures_alldata.arc')][0]); R={n[5:]:d[s:e] for n,s,e in sarc(d)}
def eight(im):
    A=np.array(im).astype(int); t=A[:40,80:120]; on=np.nonzero((t[...,3]>128).any(0))[0]; c=on[0]+on[-1]; m=np.zeros_like(t); 
    for x in range(40):
        if 0<=c-x<40: m[:,x]=t[:,c-x]
    a=np.maximum(t[...,3],m[...,3]); w=lambda q:np.where(q[...,3:]>40,q[...,:3],255); rgb=np.minimum(w(t),w(m)); return np.dstack([rgb,a]).astype(np.uint8)
def alpha(v):                                     # 16 values -> 8 bytes, eight steps between lowest and highest
    hi,lo=int(v.max()),int(v.min())
    if hi==lo: return bytes([hi,lo])+b'\0'*6
    p=[hi,lo]+[((7-i)*hi+i*lo)//7 for i in range(1,7)]; q=sum(int(np.argmin([abs(int(x)-k) for k in p]))<<3*i for i,x in enumerate(v)); return bytes([hi,lo])+q.to_bytes(6,'little')
def colour(v):
    g=v.mean(1); f=lambda x:(int(x)*31//255)<<11|(int(x)*63//255)<<5|int(x)*31//255; hi,lo=v[g.argmax()].mean(),v[g.argmin()].mean(); a,c=f(hi),f(lo)
    if a==c: return struct.pack('<HHI',a,c,0)
    p=[hi,lo,(2*hi+lo)/3,(hi+2*lo)/3]; return struct.pack('<HHI',a,c,sum(int(np.argmin([abs(x-k) for k in p]))<<2*i for i,x in enumerate(g)))
o=['// made by tools/make_digits.py: {offset, 16 bytes} of the blocks that turn the 4 of a digit picture into an 8']; prev=[]
for name,sym in(('num_player^t.bflim','digit_info'),('num_player_sel^q.bflim','digit_list')):
    r=bytearray(R[name]); w,h,f,B,W,H,m=amapof(bytes(r)); e=eight(image(bytes(r))); rows=[]
    for y in range(10):
        for x in range(10):
            p=e[4*y:4*y+4,4*x:4*x+4].reshape(16,4); k=alpha(p[:,0])+alpha(p[:,3]) if f==17 else alpha(p[:,3])+colour(p[:,:3].astype(int)); off=int(m[y,30+x]); r[off:off+16]=k; rows.append((off,k))
    o.append('static const struct{ unsigned off; unsigned char b[16]; } %s[100]={'%sym+','.join('{%d,{%s}}'%(a,','.join(map(str,k))) for a,k in rows)+'};'); prev.append(image(bytes(r))); print(name,len(r))
open(sys.argv[2],'w').write('\n'.join(o)+'\n')
if len(sys.argv)>3:        # a picture to look at
    s=Image.new('RGB',(660,350),(90,120,90))
    for i,q in enumerate(prev): q=q.resize((640,160),0); s.paste(q,(10,10+170*i),q)
    s.save(sys.argv[3])
