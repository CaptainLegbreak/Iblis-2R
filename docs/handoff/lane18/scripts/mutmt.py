"""mutmt.py VA src secs seed: random small edits (lane 13's mut) judged by mt.py's own compare (works with jump tables)"""
import sys,os,random,time,shutil
sys.path.insert(0,'/home/claude/scripts'); sys.path.insert(0,'/root/s/perm')
va,src,secs,seed=sys.argv[1],sys.argv[2],float(sys.argv[3]),int(sys.argv[4]); sys.argv=['x']
import mt, mut
random.seed(seed); VA='0x%016X'%int(va,16); d='/tmp/mm_%s_%d'%(va,os.getpid()); os.makedirs(d,exist_ok=True)
base=open(src).read(); hist={}
def ev(ts):
    ps=[]
    for i,t in enumerate(ts): p='%s/v%d.cpp'%(d,i); open(p,'w').write(t); ps.append(p)
    r=mt.judge(ps,VA); return [(r[p][1],r[p][0]['status'],(r[p][0]['problems'] or [''])[0][:110]) for p in ps]
b=ev([base])[0]; print('base',b,flush=True); pool=[(b[0],base,[])]; seen={base}; t0=time.time(); n=0; best=b[0]
while time.time()-t0<secs:
    L=[]; k=0
    while len(L)<24 and k<3000:
        k+=1; s,t,h=pool[min(int(random.expovariate(0.6)),len(pool)-1)]
        m=mut.mutate(t,False,1 if random.random()<0.6 else 2)
        if not m or m[0] in seen: continue
        seen.add(m[0]); L.append((m[0],h+m[1]))
    if not L: break
    for (t,h),(sc,st,pr) in zip(L,ev([x[0] for x in L])):
        n+=1
        if sc<best or st in('EQUAL','INCONSISTENT'):
            print('%3.0fs %d'%(time.time()-t0,n),sc,st,h,pr,flush=True); open('/tmp/mm_%s_best.cpp'%va,'w').write(t); best=min(best,sc)
            if st in('EQUAL','INCONSISTENT'): shutil.rmtree(d); sys.exit()
        if sc<9000: pool.append((sc,t,h))
    pool=sorted(pool,key=lambda x:x[0])[:10]
print('done',n,best); shutil.rmtree(d)
