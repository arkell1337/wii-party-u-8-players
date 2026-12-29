#!/usr/bin/env python3
"""textwidth.py <game dump>: line widths (font units) of the texts made in src/nexpy_8p.c against the game's own texts for the same box, in every language"""
import os,re,struct,subprocess,sys,zlib
GAME=os.path.abspath(sys.argv[1])
os.chdir(os.path.dirname(os.path.abspath(__file__))+'/..')
C=GAME+'/content/common/'; b=open(C+'bin/font.bin','rb').read()
d=zlib.decompress(b[0x31d1d:0x31d1d+0x29d6ad]); assert d[:4]==b'FFNT'
U=lambda f,o:struct.unpack('>'+f,d[o:o+struct.calcsize('>'+f)])
f=d.index(b'FINF'); cw,cm=0,0; W={}; G={}; hits=lambda s:[m.start() for m in re.finditer(s,d)]
for o in hits(b'CWDH'):
    n,s,e,nx=U('IHHI',o+4)
    if n<0x100000 and e>=s and n>=16+3*(e-s+1):
        for i in range(s,e+1): W[i]=U('bBb',o+16+3*(i-s))[2]
for o in hits(b'CMAP'):
    n,a,z,k,_,nx=U('IHHHHI',o+4)
    if n>0x100000 or k>2: continue
    if k==0: base,=U('H',o+20); G.update({c:base+c-a for c in range(a,z+1)})
    elif k==1: G.update({a+i:v for i,v in enumerate(U('%dH'%(z-a+1),o+20)) if v!=65535})
    else: n,=U('H',o+20); v=U('%dH'%(2*n),o+22); G.update(zip(v[::2],v[1::2]))
G={c:g for c,g in G.items() if g in W}
def width(s): return sum(W[G[ord(c)]] for c in s)
if __name__=='__main__':
    miss=lambda s:{c for c in s if ord(c) not in G}
    L=['EU_English','EU_French','EU_German','EU_Italian','EU_Spanish','EU_Dutch','EU_Portugal']; ix=[1,2,3,4,5,8,9]
    NAME='Convidado A'     # widest usual name
    def game(lang,file,rx):
        out={}
        for l in subprocess.run([sys.executable,'tools/msbt.py',f'{C}mess/{lang}/{file}.msbt',rx],capture_output=True,text=True).stdout.splitlines():
            k,_,t=l.partition(' = '); t=re.sub(r'\{1\.1:[^}]*\}','pontos',t); t=re.sub(r'\{[^}]*\}','',t); t=re.sub(r'\[n\d\]',NAME,t); t=t.replace('[ba]','A').replace('[0]','10')
            out[k]=max(width(''.join(c for c in x if ord(c) in G)) for x in t.split(' / '))
        return out
    # our tables, as the compiler sees them
    src=open('src/nexpy_8p.c').read(); names=['remote_text','ev_text','ball_text','island_text']
    a=src.index('static const char *const remote_text'); prog='#include <stdio.h>\n'
    for n in names:
        s=src.index(f'static const char *const {n}['); e=src.index('};',s)+2
        for m in re.finditer(r'^#define (EN2|FR2|ES2) .*$',src,re.M):
            if n=='ev_text': prog+=m[0]+'\n'
        prog+=src[s:e]+'\n'
    prog+='#define P(t,n) for(int l=0;l<12;l++) for(int i=0;i<n;i++){ printf("%s %d %d ",#t,l,i); for(const char *c=((const char*const*)t)[l*n+i];*c;c++) *c==10?printf("\\\\n"):putchar(*c); puts(""); }\nint main(){P(remote_text,6) P(ev_text,4) P(ball_text,6) P(island_text,1)}'
    os.makedirs('build',exist_ok=True); subprocess.run(['clang','-w','-x','c','-','-o','build/textdump'],input=prog.encode(),check=True)
    ours={}
    for l in subprocess.run(['build/textdump'],capture_output=True).stdout.decode('latin1').split('\n')[:-1]:
        t,g,i,s=l.split(' ',3); ours[t,int(g),int(i)]=s.replace('@',NAME).replace('^','10' if t=='remote_text' else '4').replace('~','8').replace('|','4').replace('[0]','10').replace('[3]','10').split('\\n')
    # table, entry, file, label pattern of the game's texts for that box
    for t,i,file,rx in [('island_text',0,'npg001','^npg001_ev'),('ball_text',0,'npg009','^npg009'),('ball_text',1,'npg009','^npg009'),('ball_text',2,'npg009','^npg009'),('ball_text',3,'npg009','^npg009'),('ball_text',4,'npg009','^npg009'),('ball_text',5,'npg009','^npg009'),
                        ('remote_text',1,'npg027','^npg027_0'),('ev_text',0,'npg027','^npg027_0'),('ev_text',1,'npg027','^npg027_0'),('ev_text',2,'npg027','^npg027_0'),('ev_text',3,'npg027','^npg027_0')]:
        for lang,l in zip(L,ix):
            g=game(lang,file,rx); k=max(g,key=g.get); w=[width(x.replace('`','')) for x in ours[t,l,i]]; m=set().union(*map(miss,ours[t,l,i]))
            print(f'{t:12}{i} {lang[3:]:9} ours {max(w):4} lines {w}  game max {g[k]:4} ({k})', 'WIDER' if max(w)>g[k] else '', 'NO GLYPH '+repr(m) if m else '')
