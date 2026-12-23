# refs.py VA ... : every direct call/jmp/jcc, rip-relative lea/mov and stored pointer to VA in the whole image
import sys,struct,re
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import json,bisect
img=Image(settings()['image']); B=0x140000000
F=sorted((int(r[0],16),r[1]) for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']); vs=[a for a,_ in F]
def own(a):
    i=bisect.bisect_right(vs,a)-1; return '%x%s'%(F[i][0],'' if a<F[i][0]+F[i][1] else ' (+gap)')
for x in sys.argv[1:]:
    t=int(x,16); print('== %x'%t)
    for name,va,vsz,rp,rs in img.secs:
        d=img.d[rp:rp+min(rs,vsz)]
        if name=='.text':
            for k in range(len(d)-7):
                q=struct.unpack_from('<i',d,k+1)[0]
                at=B+va+k
                if at+5+q==t: print('  rel32 at %x op %02x prev %02x in %s'%(at,d[k],d[k-1],own(at)))
        for p in(struct.pack('<Q',t),struct.pack('<Q',t-B+0x7FF76B000000)):
            k=d.find(p)
            while k>=0: print('  pointer at %x in %s'%(B+va+k,name)); k=d.find(p,k+1)
        k=d.find(struct.pack('<I',t-B))
        while k>=0: print('  rva at %x in %s'%(B+va+k,name)); k=d.find(struct.pack('<I',t-B),k+1)
