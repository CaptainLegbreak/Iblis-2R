"""p9c.py out.json : for every open function without a draft, or with a poor one, the likely Debug twins (pair2's score, top 8)"""
import json,sys,os,pickle,time
import run,judge,pair2
from pair2 import B
from multiprocessing import Pool
def _c(rs):
    S=pair2.S; o=[]
    for r in rs:
        l=[]
        for d in S.cands(r):
            z=S.z1.get(d,0)
            if z<14: continue
            x,e=S.score(r,d)
            q=S.S.get(d,set())-{r}
            if q: x*=.75
            l.append((x,e,d))
        l.sort(reverse=True); o.append((r,l[:8]))
    return o
if __name__=='__main__':
    P={int(r,16)-B:int(d,16)-B for r,d in run.load().items()}
    best={x['r']:x for x in json.load(open('best.json'))}
    n=0
    for x in best.values():
        r=int(x['r'],16)-B
        if x['ratio']>=.42 and r not in P: P[r]=int(x['d'],16)-B; n+=1
    print(len(P),'pairs,',n,'from drafts',flush=True)
    T=[]; drop=0
    for y in json.load(open('../open.json')):
        r=int(y[0],16)-B; x=best.get(y[0])
        if x and x['ratio']>=.38: continue
        T.append(r)
        if x and x['ratio']<.38 and r in P: P.pop(r); drop+=1
    S=pair2.S=pair2.Pairer(P); T=[r for r in T if r in S.F2]; print(len(T),'targets',drop,'unpaired',flush=True)
    t=time.time(); S.globs(); S.ex={}; print('globs',round(time.time()-t),flush=True)
    with Pool(3) as p: R=[y for x in p.imap_unordered(_c,[T[i:i+40] for i in range(0,len(T),40)]) for y in x]
    json.dump({'%09X'%(r+B):[['%09X'%(d+B),round(x,3),round(e,1)] for x,e,d in l] for r,l in R},open(sys.argv[1],'w'))
    print(len(R),sum(bool(l) for _,l in R))
