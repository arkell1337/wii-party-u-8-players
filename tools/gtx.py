#!/usr/bin/env python3
"""BC1 textures in Wii U .gtx files: read every mip level as an image and write it back in place (same size, format and tiling)."""
import struct,numpy as np
from PIL import Image
def addr(x,y,pitch,macro,swz):                       # byte address of 4x4 block (x,y); 8 bytes per block, 2 pipes, 4 banks
    px=(x&1)|(y&1)<<1|(x>>1&1)<<2|(x>>2&1)<<3|(y>>1&1)<<4|(y>>2&1)<<5
    if not macro: return ((x>>3)+(y>>3)*(pitch>>3))*512+px*8
    pipe=(y>>3^x>>3)&1; bank=((y>>5^x>>3)&1)|((y>>4^x>>4)&1)<<1
    bp=(pipe|bank<<1)^((swz>>8&1)|(swz>>9&3)<<1); pipe,bank=bp&1,bp>>1
    t=px*8+(((x>>5)+(pitch>>5)*(y>>4))*4096>>3)
    return (t&~0xff)<<3|bank<<9|pipe<<8|(t&0xff)
class Gtx:
    def __init__(s,path):
        s.d=bytearray(open(path,'rb').read()); o=struct.unpack('>I',s.d[4:8])[0]; s.blk={}
        while o<len(s.d):
            hs,_,_,t,sz=struct.unpack('>5I',s.d[o+4:o+24]); s.blk.setdefault(t,o+hs)
            if t==0xb: h=struct.unpack('>39I',s.d[o+hs:o+hs+0x9c])
            o+=hs+sz
        assert h[5]&0x3f==0x31 and h[12]==4; s.w,s.h,s.mips,s.swz=h[1],h[2],h[4],h[13]; s.off=h[16:29]
        s.lv=[]; p2=lambda v:1<<(v-1).bit_length()
        for l in range(s.mips):
            w,hh=max(1,s.w>>l),max(1,s.h>>l); bw,bh=(w+3)//4,(hh+3)//4; pw,ph=(bw,bh) if l==0 else ((p2(w)+3)//4,(p2(hh)+3)//4)
            macro=l<(s.swz>>16 or 99); al=(32,16) if macro else (8,8); pitch=-(-pw//al[0])*al[0]
            base=s.blk[0xc] if l==0 else s.blk[0xd]+(0 if l==1 else s.off[l-1])
            ys,xs=np.mgrid[0:bh,0:bw]; a=np.vectorize(lambda x,y:addr(int(x),int(y),pitch,macro,s.swz))(xs,ys)
            s.lv.append((w,hh,base+a))
    def blocks(s,l):                                  # -> h*w*8 bytes
        a=s.lv[l][2]; b=np.frombuffer(bytes(s.d),np.uint8); return b[a[...,None]+np.arange(8)]
    def image(s,l=0):
        b=s.blocks(l).astype(np.int32); c=[b[...,0]|b[...,1]<<8,b[...,2]|b[...,3]<<8]; bits=b[...,4]|b[...,5]<<8|b[...,6]<<16|b[...,7]<<24
        rgb=[np.stack([(v>>11&31)*255//31,(v>>5&63)*255//63,(v&31)*255//31],-1) for v in c]; four=(c[0]>c[1])[...,None]
        pal=np.stack([rgb[0],rgb[1],np.where(four,(2*rgb[0]+rgb[1])//3,(rgb[0]+rgb[1])//2),np.where(four,(rgb[0]+2*rgb[1])//3,0)],-2)
        H,W=bits.shape; out=np.zeros((H*4,W*4,3),np.uint8)
        for y in range(4):
            for x in range(4):
                i=(bits>>(2*(y*4+x)))&3; out[y::4,x::4]=np.take_along_axis(pal,i[...,None,None].repeat(3,-1),-2)[...,0,:]
        return Image.fromarray(out[:s.lv[l][1],:s.lv[l][0]])
    def put(s,img,l):
        w,h,a=s.lv[l]; H,W=a.shape; im=np.asarray(img.convert('RGB').resize((w,h),Image.LANCZOS) if img.size!=(w,h) else img.convert('RGB')).astype(np.int32)
        im=np.pad(im,((0,H*4-h),(0,W*4-w),(0,0)),'edge'); b=im.reshape(H,4,W,4,3).transpose(0,2,1,3,4).reshape(H*W,16,3)
        m=b.mean(1,keepdims=True); d=b-m; cov=np.einsum('nij,nik->njk',d,d); v=np.ones((H*W,3))
        for _ in range(8): v=np.einsum('njk,nk->nj',cov,v); v/=np.maximum(np.linalg.norm(v,axis=1,keepdims=True),1e-9)
        t=np.einsum('nij,nj->ni',d,v); q=lambda c:(np.clip(np.rint(c*[31/255,63/255,31/255]),0,[31,63,31]).astype(np.int64)@[2048,32,1])
        c0=q(m[:,0]+v*t.max(1)[:,None]); c1=q(m[:,0]+v*t.min(1)[:,None]); c0,c1=np.maximum(c0,c1),np.minimum(c0,c1)
        ex=lambda v:np.stack([(v>>11&31)*255/31,(v>>5&63)*255/63,(v&31)*255/31],-1); e0,e1=ex(c0),ex(c1)
        pal=np.stack([e0,e1,(2*e0+e1)/3,(e0+2*e1)/3],1); i=((b[:,:,None]-pal[:,None])**2).sum(-1).argmin(-1); i[c0==c1]=0
        bits=(i.astype(np.int64)<<(2*np.arange(16))).sum(1); r=np.stack([c0&255,c0>>8,c1&255,c1>>8]+[bits>>(8*k)&255 for k in range(4)],-1).astype(np.uint8).reshape(H,W,8)
        buf=np.frombuffer(s.d,np.uint8); buf.flags.writeable or None; arr=np.array(buf); arr[a[...,None]+np.arange(8)]=r; s.d=bytearray(arr.tobytes())
    def save(s,p): open(p,'wb').write(s.d)
