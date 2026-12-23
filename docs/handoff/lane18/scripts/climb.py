"""climb.py: hill-climb over named toggles. use: from climb import climb; climb(va, gen, space, start, secs)"""
import sys,os,random,time
sys.path.insert(0,'/root/s/perm')
os.chdir('/root/s/perm')
sys.argv=['x']
from perm import *
def climb(va,gen,space,start=None,secs=55,B=24,seed=0,log=True):
    random.seed(seed); T=Target('0x'+va); d='/root/s/perm/w/c%s_%d'%(va,os.getpid()); os.makedirs(d,exist_ok=True)
    cur={k:v[0] for k,v in space.items()}; cur.update(start or {})
    p=d+'/base.cpp'; open(p,'w').write(gen(cur)); dr=markers(p)
    best=evalb(T,d,[gen(cur)],dr)[0]; seen={tuple(sorted(cur.items()))}; t0=time.time(); n=0; pool=[(best,cur)]
    if log: print('start',best,flush=True)
    singles=[{**cur,k:x} for k,v in space.items() for x in v if x!=cur[k]]; random.shuffle(singles)
    while time.time()-t0<secs and best>0:
        c=[]
        while len(c)<B:
            if singles: q=singles.pop()
            else:
                q=dict(random.choice(pool[:4])[1])
                for k in random.sample(list(space),random.choice((1,1,2,2,3,4))): q[k]=random.choice(space[k])
            key=tuple(sorted(q.items()))
            if key in seen:
                if random.random()<0.002: break
                continue
            seen.add(key); c.append(q)
        if not c: break
        sc=evalb(T,d,[gen(q) for q in c],dr); n+=len(c)
        pool=sorted(pool+list(zip(sc,c)),key=lambda t:t[0])[:12]
        if pool[0][0]<best:
            best=pool[0][0]
            if log: print('%4.0fs %d best %s %s'%(time.time()-t0,n,best,{k:v for k,v in pool[0][1].items() if v!=space[k][0]}),flush=True)
    shutil.rmtree(d,True)
    return best,pool[0][1],n
