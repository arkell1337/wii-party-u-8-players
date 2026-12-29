import struct,sys
def sarc(b):
    assert b[:4]==b'SARC'; hl,=struct.unpack('>H',b[4:6]); do,=struct.unpack('>I',b[12:16]); p=hl; n,=struct.unpack('>H',b[p+6:p+8]); q=p+12; nt=q+16*n+8; r=[]
    for i in range(n):
        h,a,s,e=struct.unpack('>4I',b[q+16*i:q+16*i+16]); o=nt+(a&0xffffff)*4; r.append((b[o:b.index(b'\0',o)].decode(),do+s,do+e))
    return r
if __name__=='__main__':
    for f in sys.argv[1:]:
        b=open(f,'rb').read(); print('##',f,len(b),b[:4])
        if b[:4]==b'SARC':
            for n,s,e in sarc(b):
                x=''
                if n.endswith('bflim'): w,h=struct.unpack('>HH',b[e-0x28+0x14+8-0:e-0x28+0x14+12]); fi=b[e-0x28:e]; x=struct.unpack('>HHHBB',fi[0x1c:0x24])
                print('  ',n,hex(s),e-s,x)
