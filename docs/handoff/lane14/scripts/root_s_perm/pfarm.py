# pfarm.py OUT N PROCS VA... : perm from work/VA/ported.cpp
import sys,os,json,random,time
sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
def work(a):
    va,n=a
    import perm
    if os.path.exists(f'{perm.R}/queue/submitted/{va}') or os.path.exists(f'{perm.R}/queue/matched/{va}') : return dict(va=va,skip=1)
    try:
        src=open(f'{perm.R}/work/{va}/ported.cpp',errors='replace').read(); random.seed(int(va,16)); t=time.time()
        r=perm.run(va,src,n); return dict(va=va,b0=r[1],best=r[2],tries=r[3],res=r[4],t=round(time.time()-t))
    except Exception as e: return dict(va=va,err=repr(e)[:200])
if __name__=='__main__':
    out,n,pr=sys.argv[1:4]; L=[(v,int(n)) for v in sys.argv[4:]]
    with mp.Pool(int(pr),maxtasksperchild=20) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            f.write(json.dumps(r)+'\n'); f.flush()
