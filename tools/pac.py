import struct,zlib
def pac(b):
    n,=struct.unpack('>I',b[0x88:0x8c]); t,=struct.unpack('>I',b[0x8c:0x90]); r=[]; st=lambda o:b[o:b.index(b'\0',o)].decode()
    ndir,=struct.unpack('>I',b[0x1c:0x20])
    o=0xc0
    while o+0x30<=len(b):
        nm,h,x,xh,off,us,cs,cs2,a,c,fl,z=struct.unpack('>12I',b[o:o+48])
        if not(nm and off and fl in(0,1) and nm<0x4000): break
        r.append((st(nm)+('' if st(nm).endswith(st(x)) else '.'+st(x)),o,off,us,cs,fl)); o+=48
    return r
def get(b,e): d=b[e[2]:e[2]+e[4]]; return zlib.decompress(d) if e[5] else d
