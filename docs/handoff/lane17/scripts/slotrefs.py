"""slotrefs.py SLOT_VA: functions that reference an address rip-relatively (call [rip+x], lea, mov), with other imports they call"""
import sys,struct,json,bisect
sys.path.insert(0,'/home/claude/iblis-2r/tools')
from common import *
im=Image(settings()['image']); T=int(sys.argv[1],16)
F=sorted((int(k,16),v['size']) for k,v in functions().items()); S=[f[0] for f in F]
N={int(k,16):v for k,v in json.load(open('/home/claude/iblis-2r/build/imports.json'))['named'].items()}
data=im.read(0x1000,0x15D9000) if len(sys.argv)<3 else None
import numpy as np
a=np.frombuffer(data,dtype=np.uint8); 
def refs(t):
    v=np.lib.stride_tricks.sliding_window_view(a,4); d=v[:,0].astype(np.int64)|(v[:,1].astype(np.int64)<<8)|(v[:,2].astype(np.int64)<<16)|(v[:,3].astype(np.int64)<<24)
    d=np.where(d>=2**31,d-2**32,d); p=np.arange(len(d)); return [int(x)+BASE+0x1000 for x in np.nonzero(p+4+BASE+0x1000+d==t)[0]]
def fn(x):
    i=bisect.bisect(S,x)-1; return F[i] if F[i][0]<=x<F[i][0]+F[i][1] else None
import re
for x in refs(T):
    f=fn(x)
    if not f: continue
    b=im.read(f[0]-BASE,f[1]); im_=set()
    for m in re.finditer(b'[\xff][\x15\x25]',b):
        if m.end()+4<=len(b):
            q=f[0]+m.end()+4+struct.unpack_from('<i',b,m.end())[0]
            if 0x1415DC000<=q<0x1415DD300: im_.add(N.get(q,'%X'%q))
    print('%X'%f[0],f[1],sorted(im_)[:12])
