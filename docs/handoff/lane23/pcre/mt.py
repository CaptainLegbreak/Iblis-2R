# mt.py name [json modes]: build with specs + best modes, run match.py, keep when EQUAL
import sys,json; sys.path.insert(0,'/root/pcre'); import multi as M, gen as G, specs, os
from concurrent.futures import ThreadPoolExecutor
def go(a):
    n,m=a; kw=specs.base(n,m)
    r=M.one((n,'mt',dict(kw,modes=m))); return r
CL=json.load(open('/root/pcre/climb.json')) if os.path.exists('/root/pcre/climb.json') else {}
A=[]; v=sys.argv[1:]
while v:
    n=v.pop(0); m=json.loads(v.pop(0)) if v and v[0][0]=='{' else CL.get(n,[0,0,{}])[2]
    A.append((n,m))
with ThreadPoolExecutor(4) as ex:
    for r in ex.map(go,A): print(r[1],r[0],r[3],r[4][:400]); sys.stdout.flush()
