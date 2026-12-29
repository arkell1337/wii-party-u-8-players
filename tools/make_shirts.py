#!/usr/bin/env python3
"""make_shirts.py <game dump> <content folder>: outfits 5-8 for the boards. Running shirts (Highway Rollers, Balldozer): recolours the game's blue "1" shirt, paints the new number and writes the matching model configs -> <content folder>.
Explorer suits (GamePad Island) and waistcoats (Balldozer): the blue cloth in the new colours."""
import sys,math,re,numpy as np
from pathlib import Path
from PIL import ImageDraw,ImageFont
sys.path.insert(0,str(Path(__file__).parent)); from gtx import *
GAME,DEST=Path(sys.argv[1])/'content',Path(sys.argv[2]); P='common/ch_base/pc/mdl/pc18_athlete'; SRC=GAME/P; OUT=DEST/P; (OUT/'textures').mkdir(parents=True,exist_ok=True)
COL={5:(155,60,220),6:(140,140,150),7:(255,95,180),8:(0,195,195)}       # same as colour[] in nexpy_8p.c
font=next(p for p in ('/usr/share/fonts/liberation/LiberationSans-Bold.ttf','/usr/share/fonts/TTF/DejaVuSans-Bold.ttf','/usr/share/fonts/Adwaita/AdwaitaSans-Regular.ttf') if Path(p).exists())
base=np.asarray(Gtx(SRC/'textures/pc18_athl_b.gtx').image()).astype(float)
def digit(n,size,stretch,ang):
    f=ImageFont.truetype(font,size); im=Image.new('L',(size*2,size*2)); ImageDraw.Draw(im).text((size,size),str(n),font=f,fill=255,anchor='mm')
    im=im.resize((int(size*2*stretch),size*2),Image.LANCZOS); return im.rotate(ang,Image.BICUBIC,expand=True)
# number plates: centre plate, and the back plate cut in two by the seam at the left and right edge of the shirt
mx=base.max(-1); mn=base.min(-1); grey=(mx-mn)<40
yy,xx=np.mgrid[0:768,0:768]; plates=[((381,232),0,(312,184,450,276)),((37,150),-27,(18,96,142,220)),((731,150),27,(626,96,748,220))]
for n,c in COL.items():
    a=base.copy(); s=np.clip((mx-mn)/220,0,1)[...,None]; shade=(mx/255)[...,None]
    a=np.where(s>.12,np.array(c)*shade*s+mx[...,None]*(1-s),a)                # blue parts in the new colour, keeping their shading
    img=Image.fromarray(np.clip(a,0,255).astype(np.uint8))
    for (cx,cy),ang,(x0,y0,x1,y1) in plates:
        box=(xx>=x0)&(xx<x1)&(yy>=y0)&(yy<y1)&grey;          # plate and old number: the only grey things here
        clean=np.asarray(img).copy(); clean[box]=(228,230,232); img=Image.fromarray(clean)
        d=digit(n,84,1.25,ang); m=Image.new('L',img.size); m.paste(d,(cx-d.width//2,cy-d.height//2)); m=Image.fromarray(np.where(box,np.asarray(m),0).astype(np.uint8))
        img.paste((10,10,10),mask=m)
    g=Gtx(SRC/'textures/pc18_athl_b.gtx')
    for l in range(g.mips): g.put(img,l)
    g.save(OUT/f'textures/pc18_athl_{n}.gtx')
    for v in ('','_ibl','_rim'):
        t=(SRC/f'pc18_athlete_b{v}.mcf').read_bytes(); assert t.count(b'>pc18_athl_b<')==1; (OUT/f'pc18_athlete_{n}{v}.mcf').write_bytes(t.replace(b'>pc18_athl_b<',b'>pc18_athl_%d<'%n))
print('shirts in',OUT)

# Explorer suits
P='common/ch_base/pc/mdl/pc01_explorer'; SRC=GAME/P; OUT=DEST/P; (OUT/'textures').mkdir(parents=True,exist_ok=True)
a=np.asarray(Gtx(SRC/'textures/pc01_exp_b.gtx').image().convert('RGB')).astype(float); r,g_,b=a[...,0],a[...,1],a[...,2]; top=a.max(-1)
cloth=((b>g_*1.08)&(b>r*1.6)&((top-a.min(-1))>.55*top)&(top>6))[...,None]                                     # the knife is only faintly blue and stays
for n,c in COL.items():
    img=Image.fromarray(np.clip(np.where(cloth,np.array(c)*(top/245)[...,None],a),0,255).astype(np.uint8)); g=Gtx(SRC/'textures/pc01_exp_b.gtx')
    for l in range(g.mips): g.put(img,l)
    g.save(OUT/f'textures/pc01_exp_{n}.gtx')
    for v in ('','_ibl','_rim'):
        t=(SRC/f'pc01_explorer_b{v}.mcf').read_bytes(); k=t.count(b'>pc01_exp_b<'); print(n,v or 'plain',k); (OUT/f'pc01_explorer_{n}{v}.mcf').write_bytes(t.replace(b'>pc01_exp_b<',b'>pc01_exp_%d<'%n))
print('suits in',OUT)

# Waistcoats (The Balldozer's opening scene; the game's own fifth and sixth are blue again)
P='common/ch_base/pc/mdl/pc47_gambler'; SRC=GAME/P; OUT=DEST/P; (OUT/'textures').mkdir(parents=True,exist_ok=True)
a=np.asarray(Gtx(SRC/'textures/pc47_gambler.gtx').image().convert('RGB')).astype(float); r,g_,b=a[...,0],a[...,1],a[...,2]; top=a.max(-1)
cloth=((b>g_*1.15)&(b>r*1.6)&((top-a.min(-1))>.55*top)&(top>6))[...,None]
for n,c in COL.items():
    img=Image.fromarray(np.clip(np.where(cloth,np.array(c)*(top/235)[...,None],a),0,255).astype(np.uint8)); g=Gtx(SRC/'textures/pc47_gambler.gtx')
    for l in range(g.mips): g.put(img,l)
    g.save(OUT/f'textures/pc47_gambler_{n}.gtx')
    for v in ('','_ibl'):
        t=(SRC/f'pc47_gambler_b{v}.mcf').read_bytes(); assert t.count(b'>pc47_gambler<')==1; (OUT/f'pc47_gambler_{n}{v}.mcf').write_bytes(t.replace(b'>pc47_gambler<',b'>pc47_gambler_%d<'%n))
print('waistcoats in',OUT)
