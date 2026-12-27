"""p7.py out.jsonl : candidates for changed function links (votes from the drafts' call sites, relaxed; links whose argument count can't be right -> none), each tested by drafting up to 6 users with and without"""
import sys,json,collections,os
import run,judge,gen
from multiprocessing import Pool
def best():
    B={}
    for f in ['a5.jsonl','a6.jsonl','a7.jsonl','best.json']:
        s=open(f).read(); L=[json.loads(l) for l in s.split('\n') if l.endswith('}')] if f.endswith('l') else json.loads(s)
        if isinstance(L,dict): L=list(L.values())
        for y in L:
            if y.get('ratio',0)>B.get(y['r'],{}).get('ratio',-1): B[y['r']]=y
    return B
def cands(B,lo=.35):
    F=run.C.fmap; V=collections.defaultdict(lambda: collections.defaultdict(set)); W=collections.Counter()
    for y in B.values():
        if y.get('ratio',0)<lo: continue
        for d,(k,o) in y.get('bind',{}).items():
            if k!='f' or not o: continue
            r,w=max(o.items(),key=lambda x:x[1])
            if w<2 or w<.6*sum(o.values()): continue
            V[d][r].add(y['r']); W[d,r]+=w
    J=[]
    for d,o in V.items():
        tot=sum(map(len,o.values()))
        for r,s in o.items():
            n=len(s)
            if F.get(d)==r or n<.34*tot or (n<2 and W[d,r]<4): continue
            J.append((n,d,r))
    return J
def w(a):
    d,r,vs=a; o=[]; old=run.C.fmap.get(d)
    for y in vs:
        q=[]
        for m in (0,1):
            run.C.fmap.pop(d,None); x=r if m else old
            if x: run.C.fmap[d]=x
            try:
                t=run.C.draft(y['r'],y['d'],y['T'])[1]; p=f"/tmp/p7_{os.getpid()}.cpp"; open(p,'w').write(t); q.append(round(judge.loose(run.compile_all([p])[p],p,y['r'])['ratio'],3))
            except Exception as e: q.append(None)
        o.append((y['r'],*q))
    run.C.fmap.pop(d,None)
    if old: run.C.fmap[d]=old
    return d,r,old,o
if __name__=='__main__':
    run.init(); B=best(); J=[(n,d,r) for n,d,r in cands(B)]; print('votes',len(J))
    v=[x for x in json.load(open('/tmp/bad2.cand.json'))]; J+=[(0,d,None) for d in v]
    had=set()
    if os.path.exists(sys.argv[1]): had={(x[0],x[1]) for x in map(json.loads,open(sys.argv[1]))}
    U=collections.defaultdict(list)
    for y in B.values():
        if y.get('osize',9999)<1200 and 'ratio' in y:
            for d in y.get('bind',{}): U[d].append(y)
    L=[]
    for n,d,r in J:
        if (d,r) in had: continue
        vs=sorted((y for y in U[d] if not r or r in y['bind'][d][1]),key=lambda y:-y['ratio'])[:6] or sorted(U[d],key=lambda y:-y['ratio'])[:6]
        if vs: L.append((d,r,vs))
    print(len(L),sum(len(x[2]) for x in L),flush=True)
    if len(sys.argv)>2: sys.exit()
    f=open(sys.argv[1],'a')
    for x in Pool(int(os.environ.get('JOBS','2')),run.init).imap_unordered(w,L): f.write(json.dumps(x)+'\n'); f.flush()
    print('end')
