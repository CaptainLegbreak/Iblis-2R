# farm.py OUT N PROCS LISTFILE : run perm over a list; appends JSON lines; stop when /root/s/perm/STOP exists
import sys,os,json,random,time
sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
def work(a):
    va,n,hk=a
    if os.path.exists('/root/s/perm/STOP'): return None
    import perm
    perm.H=hk
    if any(os.path.isdir(f'{perm.R}/queue/{q}/{va}') for q in('matched','submitted')) or os.path.exists(f'{perm.R}/queue/claimed/{va}.json'): return dict(va=va,skip=1)
    try:
        src=open(f'{perm.R}/queue/attempted/{va}/best.cpp',errors='replace').read(); random.seed(int(va,16)+n); t=time.time()
        r=perm.run(va,src,n); return dict(va=va,b0=r[1],best=r[2],tries=r[3],res=r[4],t=round(time.time()-t))
    except Exception as e: return dict(va=va,err=repr(e)[:200])
if __name__=='__main__':
    LIB={x[0][-9:]:x[2] for x in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}   # library code is off limits
    out,n,pr,lf=sys.argv[1:5]; L=open(lf).read().split(); done=set()
    if os.path.exists(out): done={json.loads(l)['va'] for l in open(out)}
    L=[(v,int(n),os.environ.get('H')=='1') for v in L if v not in done and v!='-' and LIB.get(v)!='middleware' and not ('1407E2E00'<=v<'140818400' or '140EB0E20'<=v<'1410E74F0' or '140850000'<=v<'140860000' or '140920000'<=v<'1409D0000')]   # PopcornFX is lane 18's
    with mp.Pool(int(pr),maxtasksperchild=20) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
