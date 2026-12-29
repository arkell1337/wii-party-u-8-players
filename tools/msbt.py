# msbt.py <file.msbt> [regex] : label = text of a message file
import sys,struct,re
d=open(sys.argv[1],'rb').read(); E='>' if d[8:10]==b'\xfe\xff' else '<'; p=0x20; S={}
while p+16<=len(d):
    m=d[p:p+4]; n,=struct.unpack(E+'I',d[p+4:p+8])
    if not m.isalnum(): break
    S[m]=d[p+16:p+16+n]; p=(p+16+n+15)&~15
L=S[b'LBL1']; n,=struct.unpack(E+'I',L[:4]); lab={}
for i in range(n):
    c,o=struct.unpack(E+'II',L[4+8*i:12+8*i])
    for _ in range(c): k=L[o]; s=L[o+1:o+1+k].decode(); ix,=struct.unpack(E+'I',L[o+1+k:o+5+k]); lab[ix]=s; o+=5+k
T=S[b'TXT2']; n,=struct.unpack(E+'I',T[:4]); of=list(struct.unpack(E+'%dI'%n,T[4:4+4*n]))+[len(T)]
for i in sorted(lab,key=lab.get):
    if len(sys.argv)>2 and not re.search(sys.argv[2],lab[i]): continue
    t=T[of[i]:of[i+1]]; o=0; s=''
    while o+1<len(t):
        c,=struct.unpack(E+'H',t[o:o+2]); o+=2
        if c==0xe: g,ty,sz=struct.unpack(E+'3H',t[o:o+6]); s+='{%d.%d:%s}'%(g,ty,t[o+6:o+6+sz].hex()); o+=6+sz
        elif c==0xf: o+=4
        elif c: s+=chr(c)
    print(lab[i],'=',s.replace('\n',' / '))
