# dat.py ADDR [f]: string (or 4 floats/ints with a second argument) at an image address
import sys,struct
d=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
a=int(sys.argv[1],16)-0x140000000
for i in range(n):
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+i*40+8)
    if va<=a<va+max(vs,rs):
        f=rp+a-va; print(d[f:f+80].split(b'\0')[0] if len(sys.argv)<3 else (struct.unpack_from('<4f',d,f),struct.unpack_from('<4i',d,f)))
