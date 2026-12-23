# refscan.py ADDR... : open functions whose code refers to one of these addresses (rip-relative), with size and earlier attempts
import sys,os,struct
sys.path.insert(0,'/home/claude/iblis-2r/contrib/families/near'); sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from mf import F
from img import rd
T={int(a,16) for a in sys.argv[1:]}; Q={q:set(os.listdir('queue/'+q)) for q in('submitted','matched','attempted')}
for v in sorted(F):
    n='%X'%v
    if n in Q['submitted'] or n in Q['matched']: continue
    b=rd(v,F[v])
    if not b: continue
    u=struct.unpack_from; hit=set()
    for k in range(len(b)-3):
        d=v+k+4+u('<i',b,k)[0]
        if d in T: hit.add(d)
    if hit: print(n,F[v],int(n in Q['attempted']),*['%X'%h for h in hit])
