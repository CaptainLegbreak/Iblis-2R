# al.py VA [size]: listing with resolved addresses, strings, names
import sys,re,json; sys.path.insert(0,'/root')
import bt
from sd import *
v=sys.argv[1]; a0=int(v,16)
def rd(x,n): 
    try: return img.read(x-0x140000000,n)
    except Exception: return b''
D=bt.dis('0x'+v)
for i,(a,t) in enumerate(D):
    m=re.search(r'rip ([+-]) (0x\w+)',t); x=''
    if m:
        nx=D[i+1][0] if i+1<len(D) else a+7
        g=a0+nx+int(m[2],16)*(1 if m[1]=='+' else -1); t=re.sub(r'\[rip [+-] 0x\w+\]','[%X]'%g,t)
        if t.startswith('lea') :
            s=rd(g,60).split(b'\0')[0]
            if len(s)>2 and all(31<c<127 for c in s): x='  ; "%s"'%s.decode()
        elif 'xmm' in t or t.startswith(('mul','add','div','sub','comi')):
            import struct
            b=rd(g,16)
            if len(b)==16 and 0x141700000<g<0x141900000: x='  ; %s'%(['%g'%f for f in struct.unpack('<4f',b)])
    print('+%x %s%s'%(a,t,x))
