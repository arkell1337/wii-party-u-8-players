import struct,numpy as np
from PIL import Image
BPE={9:4,12:8,14:16,17:16,15:8,16:8,3:2}
def amap(x,y,pitch,B,swz):
    x0,x1,x2=x&1,x>>1&1,x>>2&1; y0,y1,y2=y&1,y>>1&1,y>>2&1
    o={8:(x0,y0,x1,x2,y1,y2),16:(y0,x0,x1,x2,y1,y2),4:(x0,x1,y0,x2,y1,y2),2:(x0,x1,x2,y0,y1,y2)}[B]
    px=sum(v<<i for i,v in enumerate(o))*B
    pipe=(y>>3^x>>3)&1; bank=((y>>5^x>>3)&1)|((y>>4^x>>4)&1)<<1
    bp=(pipe|bank<<1)^((swz&1)|(swz>>1&3)<<1); pipe=bp&1; bank=bp>>1
    t=px+(((x>>5)+(pitch>>5)*(y>>4))*512*B>>3)
    return (t&~0xff)<<3|bank<<9|pipe<<8|(t&0xff)
def info(d): h=d[-0x28:]; return struct.unpack('>HHHBB',h[0x1c:0x24])
def amapof(d):
    w,h,al,f,sw=info(d); B=BPE[f]; bc=f>=12; W=(w+3)&~3; H=(h+3)&~3; n=4 if bc else 1
    bw=max(1,W//n); bh=max(1,H//n); pitch=-(-bw//32)*32; ys,xs=np.mgrid[0:bh,0:bw]; return w,h,f,B,W,H,amap(xs,ys,pitch,B,sw>>5)
def ablk(b):
    a0,a1=b[...,0].astype(int),b[...,1].astype(int); bits=sum(b[...,2+i].astype(np.int64)<<(8*i) for i in range(6))
    p=[a0,a1]+[np.where(a0>a1,((7-i)*a0+i*a1)//7,((5-i)*a0+i*a1)//5 if i<5 else 0) for i in range(1,5)]+[np.where(a0>a1,(2*a0+5*a1)//7,0),np.where(a0>a1,(a0+6*a1)//7,255)]
    p=np.stack(p,-1); ix=np.stack([bits>>(3*i)&7 for i in range(16)],-1); v=np.take_along_axis(p,ix,-1); h,w=v.shape[:2]
    return v.reshape(h,w,4,4).transpose(0,2,1,3).reshape(h*4,w*4).astype(np.uint8)
def cblk(b):
    b=b.astype(np.int64); c=[b[...,0]|b[...,1]<<8,b[...,2]|b[...,3]<<8]; r=[np.stack([(v>>11)*255//31,(v>>5&63)*255//63,(v&31)*255//31],-1) for v in c]; g=(c[0]>c[1])[...,None]
    p=np.stack([r[0],r[1],np.where(g,(2*r[0]+r[1])//3,(r[0]+r[1])//2),np.where(g,(r[0]+2*r[1])//3,0)],-2); bits=b[...,4]|b[...,5]<<8|b[...,6]<<16|b[...,7]<<24
    ix=np.stack([bits>>(2*i)&3 for i in range(16)],-1); v=np.take_along_axis(p,ix[...,None],-2); h,w=v.shape[:2]; return v.reshape(h,w,4,4,3).transpose(0,2,1,3,4).reshape(h*4,w*4,3).astype(np.uint8)
def image(d):
    w,h,f,B,W,H,m=amapof(d); a=np.frombuffer(d,np.uint8); b=a[m[...,None]+np.arange(B)]
    if f==9: im=b
    elif f==12: im=np.dstack([cblk(b),np.full((H,W),255,np.uint8)])
    elif f==14: im=np.dstack([cblk(b[...,8:]),ablk(b[...,:8])])
    elif f==17: l=ablk(b[...,:8]); im=np.dstack([l,l,l,ablk(b[...,8:])])
    elif f in(15,16): l=ablk(b); im=np.dstack([l,l,l,np.full_like(l,255) if f==15 else l])
    elif f==3: im=np.dstack([b[...,0]]*3+[b[...,1]])
    return Image.fromarray(im[:h,:w].copy(),'RGBA')
