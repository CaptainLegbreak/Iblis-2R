# perm.py VA[:src] ... : search source variants. env N=variants per function, B=batch, H=1 hacks
import sys,os,random,time,difflib,shutil,json,hashlib
sys.path.insert(0,'/root/s/perm')
from score import *
import mut
N=int(os.environ.get('N','400')); B=int(os.environ.get('B','32')); H=os.environ.get('H')=='1'
def evalb(T,d,texts,dr):
    ps=[]
    for i,t in enumerate(texts):
        p=f'{d}/v{i}.cpp'; open(p,'w').write(t); ps.append(p)
    r=compile_units(ps); out=[]
    for p in ps:
        try: out.append(score(T,p,r[p],dr) if r.get(p) else 9999)
        except Exception as e: out.append(9999)
    return out
def final(va,text):
    d=f'{R}/work/{va}'; os.makedirs(d,exist_ok=True); p=f'{d}/perm.cpp'; open(p,'w').write(text)
    try: r=match.run('0x'+va,p,IMG,log=False)
    except SystemExit as e: return 'EXIT',[str(e)]
    return r['status'],r['problems'][:4]
def minimise(T,d,base,text,dr):
    a=base.splitlines(True); b=text.splitlines(True)
    for _ in range(6):
        ops=[o for o in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes() if o[0]!='equal']
        if not ops: break
        cand=[''.join(b[:k]+a[i:j]+b[l:]) for _,i,j,k,l in ops]
        sc=evalb(T,d,cand,dr); g=[c for c,s in zip(cand,sc) if s==0]
        if not g: break
        b=min(g,key=lambda c:sum(1 for o in difflib.ndiff(a,c.splitlines(True)) if o[0] in '+-')).splitlines(True)
    s=''.join(b)
    for m in list(re.finditer(r'auto (t\d+_\d+) = (.+);\n',s)):
        c=s.replace(m[0],'',1); u=re.findall(r'\b%s\b'%m[1],c)
        if len(u)!=1: continue
        c=re.sub(r'\b%s\b'%m[1],lambda _:m[2] if re.fullmatch(r'[\w.\->\[\]]+(\(.*\))?',m[2]) else '('+m[2]+')',c)
        if evalb(T,d,[c],dr)[0]==0: s=c
    return s
def run(va,base,n=N,log=print):
    T=Target('0x'+va); d=f'/root/s/perm/w/{va}'; os.makedirs(d,exist_ok=True); t0=time.time()
    p=f'{d}/base.cpp'; open(p,'w').write(base); dr=markers(p)
    b0=evalb(T,d,[base],dr)[0]
    if b0>=9999: return va,b0,b0,0,None
    pool=[(b0,base,[])]; seen={base}; done=0; fails=set(); best=b0; stale=0
    if b0==0:
        st,pr=final(va,base)
        if st in('EQUAL','INCONSISTENT'): return va,0,0,0,st
        # masked difference only: let the search run from a penalty
        pool=[(0.5,base,[])]; best=0.5
    while done<n:
        texts=[];meta=[]
        while len(texts)<B:
            s,t,h=pool[min(int(random.expovariate(0.6)),len(pool)-1)]
            m=mut.mutate(t,H,1 if random.random()<0.7 else 2)
            if not m: 
                stale+=1
                if stale>2000: break
                continue
            if m[0] in seen: 
                stale+=1
                if stale>5000: break
                continue
            seen.add(m[0]); texts.append(m[0]); meta.append(h+m[1])
        if not texts: break
        sc=evalb(T,d,texts,dr); done+=len(texts)
        for q,t,h in zip(sc,texts,meta):
            if q>=9999: continue
            if q<=0.05 and t not in fails:
                st,pr=final(va,t)
                if st in('EQUAL','INCONSISTENT'):
                    m=minimise(T,d,base,t,dr); st2,pr=final(va,m)
                    if st2 not in('EQUAL','INCONSISTENT'): m=t; st2,pr=final(va,t)
                    open(f'{R}/work/{va}/permok.cpp','w').write(m); shutil.rmtree(d,ignore_errors=True)
                    return va,b0,0,done,st2+' '+','.join(h)+' '+' '.join(pr[1:2])[:200]
                fails.add(t); q=0.5
            pool.append((q,t,h))
        pool.sort(key=lambda x:(x[0],len(x[2]))); pool=pool[:12]
        if pool[0][0]<best: best=pool[0][0]
    open(f'{R}/work/{va}/permbest.cpp','w').write(pool[0][1]) if best<b0 and os.path.isdir(f'{R}/work/{va}') else None
    shutil.rmtree(d,ignore_errors=True)
    return va,b0,best,done,None
if __name__=='__main__':
    for a in sys.argv[1:]:
        v,_,f=a.partition(':'); f=f or f'{R}/queue/attempted/{v}/best.cpp'; os.makedirs(f'{R}/work/{v}',exist_ok=True)
        random.seed(int(v,16)+int(os.environ.get('S','0'))); t=time.time(); r=run(v,open(f,errors='replace').read()); print(*r,round(time.time()-t,1),flush=True)
