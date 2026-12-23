import sys,os,subprocess,json,glob
from multiprocessing.pool import ThreadPool
L=[l.split() for l in open('/tmp/low.txt')]
R='/home/claude/iblis-2r/'
def one(l):
    v=[x for x in l if len(x)==9 and x.startswith('14')][0]
    if any(os.path.exists(f'{R}queue/{q}/{v}') for q in('matched','submitted')): return
    c=[f for f in glob.glob(f'{R}work/{v}/permbest.cpp')+glob.glob(f'{R}work/{v}/permok.cpp')+[f'{R}queue/attempted/{v}/best.cpp'] if os.path.exists(f)]
    for f in c[:3]:
        os.makedirs(f'work/{v}',exist_ok=True); open(f'work/{v}/candidate.cpp','w').write(open(f,errors='replace').read())
        o=subprocess.run(['python3','tools/match.py',v],capture_output=True,text=True).stdout
        if o.startswith('EQUAL') or '\nEQUAL' in o: print(v,f,[x for x in o.split('\n') if 'home slot' in x],flush=True); break
os.chdir('/home/claude/r2'); ThreadPool(3).map(one,L); print('END',flush=True)
