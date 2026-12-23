# evo.py VA SECONDS base1.cpp [base2.cpp..] : parallel mutation search, 4 workers, batches of 24; prints best; H env =1 helpers mutated too. FEAT env = regex that must match (n>=1) gives a bonus
import sys,os,random,time
sys.argv,ARGS=[sys.argv[0],sys.argv[1]],sys.argv[1:]
sys.path.insert(0,'/root/scripts'); sys.path.insert(0,'/root/s/perm')
import pv,perm,mut,seqf,re
RX=os.environ.get('FEAT'); PEN=float(os.environ.get('PEN','30'))
def job(a):
    i,ch=a
    if not RX: return pv.job(a)
    return [(s if (f or s>=9999) else s+PEN,l,t) for s,f,l,t in seqf.job((sys.argv[1],seqf.SPILLIV if RX=='1' else RX,i,ch))]
from multiprocessing import Pool
H=os.environ.get('H')=='1'
def mk(a):
    seed,t,k=a; random.seed(seed)
    try: m=mut.mutate(t,H,k)
    except Exception: return None
    return m
if __name__=='__main__':
    va,secs=ARGS[0],int(ARGS[1]); t0=time.time(); random.seed(t0)
    pool=[(9999,open(f).read(),(os.path.basename(f),)) for f in ARGS[2:]]; seen=set(); n=0
    with Pool(4) as P:
        r=P.map(job,[(900+i,[(0,t)]) for i,(_,t,_) in enumerate(pool)]); pool=[(x[0][0],p[1],p[2]) for x,p in zip(r,pool)]; print([p[0] for p in pool],flush=True)
        best=min(p[0] for p in pool); mx=int(os.environ.get('POOL','24'))
        while time.time()-t0<secs:
            jobs=[]
            for _ in range(800):
                p=pool[min(int(random.expovariate(0.18)),len(pool)-1)]; jobs.append((random.random(),p[1],random.choice((1,1,1,2,2,3)),p[2]))
            ms=P.map(mk,[j[:3] for j in jobs],chunksize=16); it=[]
            for j,m in zip(jobs,ms):
                if m and m[0] not in seen: seen.add(m[0]); it.append((j[3]+tuple(m[1]),m[0]))
            res=[r for x in P.imap_unordered(job,[(i,it[k:k+24]) for i,k in enumerate(range(0,len(it),24))]) for r in x]; n+=len(res)
            for (q,_,t),lab in ((r,None) for r in res):
                if q<9999: pool.append((q,t,('h',)))
            # keep distinct scores: at most 3 per score
            pool.sort(key=lambda x:(x[0],len(x[1]))); c={}; np=[]
            for p in pool:
                k=round(p[0],2); c[k]=c.get(k,0)+1
                if c[k]<=3: np.append(p)
            pool=np[:mx]
            if pool[0][0]<best:
                best=pool[0][0]; open('/tmp/evo_%s.cpp'%va,'w').write(pool[0][1]); print(round(time.time()-t0),n,best,flush=True)
                if best<=0.05:
                    f=perm.final(va,pool[0][1]); print(str(f)[:300],flush=True)
                    if f[0] in('EQUAL','INCONSISTENT'): break
        for i,q in enumerate(pool[:12]): open('/tmp/evop_%s_%d.cpp'%(va,i),'w').write(q[1])
        print('end',n,best,[p[0] for p in pool][:12])
