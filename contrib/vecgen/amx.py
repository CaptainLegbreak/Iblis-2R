#!/usr/bin/env python3
# amx.py VA SECS [FROM.cpp]: automut again and again from the best so far, one mutation set after another; the best source is kept in /tmp/amx.VA.cpp
import sys,os,json,subprocess,time
v=sys.argv[1]; end=time.time()+float(sys.argv[2])
src=open(sys.argv[3] if len(sys.argv)>3 else f'work/{v}/candidate.cpp').read(); best=10**9; k=0; since=0
SETS=os.environ.get('SETS','12 3 4 5 6 7 8').split()
while time.time()<end and since<len(SETS):
    i=f'/tmp/amx.{v}.in'; o=f'/tmp/amx.{v}.out'
    json.dump(dict(va=v,best=1000,src=src),open(i,'w'))
    try: os.remove(o)
    except: pass
    st=SETS[k%len(SETS)]; k+=1; since+=1
    try: subprocess.run(['python3','contrib/automut.py',v,o,'2'],env={**os.environ,'FROM':i,'MSET':st,'LIM':os.environ.get('LIM','150')},capture_output=True,timeout=max(5,end-time.time()))
    except subprocess.TimeoutExpired: pass
    if not os.path.exists(o): continue
    for l in open(o):
        r=json.loads(l)
        if r.get('src') and r['best']<min(best,r.get('base',10**9)): best=r['best']; src=r['src']; since=0; k-=1; print(v,st,r['best'],r['how'],flush=True); open(f'/tmp/amx.{v}.cpp','w').write(src)
    if best==0: break
print(v,'end',best)
