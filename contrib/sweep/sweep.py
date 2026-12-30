#!/usr/bin/env python3
"""python3 contrib/sweep/sweep.py base                    score every open function's best source (a minute)
python3 contrib/sweep/sweep.py GEN[,GEN] MAX [MIN]     try those rewrites (muts.py) on every function scoring MIN..MAX
python3 contrib/sweep/sweep.py show VA GEN TAG > x.cpp print the source of one hit; then match.py --scratch and read it
Scores are kept in <temporary folder>/iblis_sweep_base.jsonl. A hit is a hint at what the original knew, not a match:
write it into the source in plain code, with the evidence, before you submit."""
import sys,os,json,time
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from sweeplib import *
import muts
Q=os.path.join(ROOT_,'queue'); LOG=os.path.join(tempfile.gettempdir(),'iblis_sweep_base.jsonl')
def best(v): return os.path.join(Q,'attempted',v,'best.cpp')
def is_open(v): return os.path.exists(best(v)) and not any(os.path.isdir(os.path.join(Q,d,v)) for d in('matched','submitted'))
def main(a):
    if not a: sys.exit(__doc__)
    if a[0]=='show':
        for t,x in getattr(muts,a[2])(open(best(a[1])).read()):
            if t==a[3]: print(x); return
        sys.exit('no such tag')
    if a[0]=='base':
        items=[(v,'base',open(best(v)).read()) for v in sorted(os.listdir(os.path.join(Q,'attempted'))) if is_open(v) and va_key('0x'+v) in F]
        r=run(items); open(LOG,'w').write(''.join(json.dumps(x)+'\n' for x in r)); print(len(r),'scored'); return
    if not os.path.exists(LOG): sys.exit('run "base" first')
    base={v:b for b,_,_,v,_ in map(json.loads,open(LOG))}; mx=int(a[1]); mn=int(a[2]) if len(a)>2 else 1; items=[]
    for v,b in base.items():
        if not mn<=b<=mx or not is_open(v): continue
        s=open(best(v)).read(); seen={s}
        for g in a[0].split(','):
            for t,x in getattr(muts,g)(s):
                if x not in seen: seen.add(x); items.append((v,t,x))
    print(len(items),'sources'); r=run(items)
    for x in sorted((x[0],base[x[3]],x[3],x[4],x[1]-x[2]) for x in r if x[0]<base[x[3]]): print(*x)
if __name__=='__main__': main(sys.argv[1:])
