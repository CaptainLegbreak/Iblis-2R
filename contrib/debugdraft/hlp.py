"""test alternative bodies of an inlined helper over many drafts: hlp.run(v,{name:fn(segment)->segment},n)"""
import json,run,judge,os,re,sys,collections
from multiprocessing import Pool
def seg(t,v):
    i=t.find(f'\nnamespace dbg_{v} {{')
    if i<0: return None
    j=t.find('\n}\n',i)
    # the namespace's own closing brace: first line '}' followed by namespace / wrappers at depth 0
    d=0;k=t.index('{',i)
    for m in re.finditer(r'[{}]',t[k:]):
        d+=1 if m[0]=='{' else -1
        if d==0: return i,k+m.end()
    return None
def users(v,n,lo=.35,hi=1.0,maxs=1500):
    b=json.load(open('best.json')); b=b if isinstance(b,list) else list(b.values()); o=[]
    for y in sorted(b,key=lambda y:y['osize']):
        p=f"w/c/{y['r']}_{y['T']}.cpp"
        if lo<y['ratio']<hi and y['osize']<maxs and os.path.exists(p) and f'\nnamespace dbg_{v} {{' in open(p).read(): o.append((y['r'],p))
    return o[::max(1,len(o)//n)][:n]
def score(a):
    i,L=a; ps=[p for _,p in L]; R=run.compile_all(ps); o={}
    for v,p in L:
        try: o[v]=round(judge.loose(R[p],p,v)['ratio'],4)
        except Exception: o[v]=None
    return i,o
def test(v,F,n=24,procs=3,U=None):
    U=U or users(v,n); J=[]
    F={'base':lambda s:s,**F}
    for k,(nm,f) in enumerate(F.items()):
        L=[]
        for r,p in U:
            t=open(p).read(); i,j=seg(t,v); x=t[:i]+f(t[i:j])+t[j:]; q=f'/tmp/hl_{v}_{k}_{r}.cpp'; open(q,'w').write(x); L.append((r,q))
        for z in range(0,len(L),8): J.append((nm,L[z:z+8]))
    R=collections.defaultdict(dict)
    with Pool(procs,run.init) as P:
        for nm,o in P.imap_unordered(score,J): R[nm].update(o)
    b=R['base']; out=[]
    for nm in F:
        d=[R[nm].get(r)-b[r] for r in b if b[r] is not None and R[nm].get(r) is not None]
        out.append((round(sum(d)/max(1,len(d)),4),sum(x>.003 for x in d),sum(x<-.003 for x in d),len(d),nm))
    return sorted(out,reverse=True)
