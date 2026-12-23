# tries textual variants in parallel shadow roots; prints the result per variant, leaves the best in work/<va>/candidate.cpp
import sys,subprocess,os,json,re,shutil,queue
from concurrent.futures import ThreadPoolExecutor
R=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+''; SH=queue.Queue()
for i in eval(os.environ.get('SHN','(1,2,3,4)')): SH.put(f'/root/sh/{i}')
def run(va,src):
    s=SH.get()
    try:
        wd=f'{s}/work/{va}'; os.makedirs(wd,exist_ok=True)
        for x in ('tries.json','best.cpp'):
            if os.path.exists(wd+'/'+x): os.remove(wd+'/'+x)
        open(wd+'/candidate.cpp','w').write(src)
        r=subprocess.run([sys.executable,s+'/tools/match.py','0x'+va,'--scratch'],cwd=s,capture_output=True,text=True)
        L=[l.strip() for l in (r.stdout+r.stderr).split('\n') if l.strip() and not l.startswith('(scratch')]
        d=None
        try: d=json.load(open(wd+'/tries.json'))[-1].get('distance')
        except Exception: pass
        if L and L[0].startswith(('EQUAL','INCONS')): d=0
        if d:
            o=subprocess.run([sys.executable,__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/sd.py',va,'0'],env=dict(os.environ,SDR=s),capture_output=True,text=True).stdout
            n=sum(1 for l in o.split('\n') if l[:3] in(' - ',' + '))
            mm=re.search(r'(\d+) byte\(s\) differ',L[1] if len(L)>1 else '')
            if n: return (int(mm.group(1)) if mm else 1000+n),L[1] if len(L)>1 else ''
        return d,' | '.join(L[:2])[:230]
    finally: SH.put(s)
def tryall(va,base,variants,quiet=False):
    jobs=[]
    for name,reps in variants:
        s=base; bad=False
        for a,b in reps:
            if a not in s: print(name,'NOT FOUND',a[:60]); bad=True; break
            s=s.replace(a,b)
        if not bad: jobs.append((name,s))
    best=(10**9,None,None)
    with ThreadPoolExecutor(4) as ex:
        for (name,s),(d,t) in zip(jobs,ex.map(lambda j:run(va,j[1]),jobs)):
            if not quiet: print('%-14s %s  %s'%(name,d,t.split(':',1)[-1][:60] if d else t),flush=True)
            if d is not None and d<best[0]: best=(d,name,s)
    print('BEST',best[0],best[1])
    return best
def keep(va,best): open(f'{R}/work/{va}/candidate.cpp','w').write(best[2])
def show(va,base,reps,pat=None,ctx=0):
    s=base
    for a,b in reps:
        assert a in s,a[:50]; s=s.replace(a,b)
    sh=SH.get(); 
    try:
        wd=f'{sh}/work/{va}'; os.makedirs(wd,exist_ok=True); open(wd+'/candidate.cpp','w').write(s)
        subprocess.run([sys.executable,sh+'/tools/match.py','0x'+va,'--scratch'],cwd=sh,capture_output=True)
        o=subprocess.run([sys.executable,__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/sd.py',va,str(ctx)],env=dict(os.environ,SDR=sh),capture_output=True,text=True).stdout
    finally: SH.put(sh)
    return '\n'.join(l for l in o.split('\n') if not pat or re.search(pat,l))
