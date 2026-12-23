# climb.py name... : greedy search over how each callee is given (p prototype, b noinline body, n natural static, f forced inline)
import sys,json,time; sys.path.insert(0,'/root/pcre'); from clib import *; from concurrent.futures import ProcessPoolExecutor as P
import specs
def one(a):
    n,M,tag=a
    try:
        kw=specs.base(n,M); r=score(n,G.gen(n,modes=M,**kw)[0],tag)
    except Exception as e: r=(0,0,repr(e)[:150])
    return M,r
def climb(n,ex,limit=50):
    kw=specs.base(n); t,o,i=G.gen(n,**kw); D=[x for x in o if x in G.FN and x!=n]; T0=time.time()
    S=[{},{x:'b' for x in D}]; R=list(ex.map(one,[(n,M,'c%d'%k) for k,M in enumerate(S)])); best=max(R,key=lambda r:r[1][0]); 
    print('%X'%G.FN[n],n,'proto',R[0][1],'bodies',R[1][1])
    while time.time()-T0<limit and best[1][0]<1:
        C=[]
        for x in D+i:
            for m in 'pbnf':
                if m!=best[0].get(x,'p' if x in D else 'n') and not(x in i and m in 'pbn'): C.append(dict(best[0],**{x:m}))
        if not C: break
        R=list(ex.map(one,[(n,M,'c%d'%k) for k,M in enumerate(C)])); b=max(R,key=lambda r:r[1][0])
        if b[1][0]<=best[1][0]: break
        best=b; print('   ',b[1],{k:v for k,v in b[0].items() if v!='p'}); sys.stdout.flush()
    if best[1][0]>=1:   # minimise
        M=dict(best[0])
        for x in list(M):
            q={k:v for k,v in M.items() if k!=x}
            if one((n,q,'m'))[1][0]>=1: M=q
        best=(M,best[1]); print('   MIN',M)
    J='/root/pcre/climb.json'; 
    try: j=json.load(open(J))
    except Exception: j={}
    j[n]=[best[1][0],best[1][1],{k:v for k,v in best[0].items() if v!='p'}]; json.dump(j,open(J,'w'),indent=0)
if __name__=='__main__':
    with P(4) as ex:
        for n in sys.argv[1:]: climb(n,ex)
