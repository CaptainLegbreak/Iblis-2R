# refs.py VA... : rel32 calls/jumps/leas to each and absolute pointers in the image
import sys,os,struct,re; sys.path.insert(0,'/home/claude/s'); os.chdir('/home/claude/iblis-2r'); import vt, numpy as np
d=vt.d; o0=vt.off(0x140001000); n=0x15d8000
b=np.frombuffer(d,dtype=np.uint8,count=n+4,offset=o0).astype(np.int64)
v=b[:-3]|(b[1:-2]<<8)|(b[2:-1]<<16)|(b[3:]<<24); v=np.where(v>=1<<31,v-(1<<32),v)
t=v+np.arange(len(v))+0x140001004
for a in sys.argv[1:]:
    x=int(a,16); r=[]
    for i in np.nonzero(t==x)[0]:
        i=int(i); r.append('%x %s'%(0x140001000+i-3,d[o0+i-3:o0+i].hex()))
    p=[hex(m.start()) for m in re.finditer(re.escape(struct.pack('<Q',x)),d)]
    print(a,r,'ptr',p)
