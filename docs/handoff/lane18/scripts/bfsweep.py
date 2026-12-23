"""bfsweep.py OUT PROCS LIST : capacity words with the top bit as a flag become 63+1 bit fields"""
import sys,os,json,re,shutil; sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
R='/home/claude/iblis-2r'
H=r'(?:\(\s*(?:unsigned )?(?:long long|__int64|size_t)\s*\)\s*)?0x8000000000000([0-9A-Fa-f]{3})(?:[uUlL]*)'
def conv(s,mode):
    names=set(re.findall(r'\b(\w+)\s*(?:=|&=|\()\s*'+H,s)); names={n[0] for n in names}|{m for m in re.findall(r'\b(\w+)\s*&\s*'+H.replace('([0-9A-Fa-f]{3})','000'),s)}
    names={n for n in names if re.search(r'(?:unsigned long long|size_t|uint64_t|long long|__int64)\s+(?:\w+\s*,\s*)*%s\s*;'%n,s)}
    if not names: return None
    for n in names:
        o=n+'Own'
        s=re.sub(r'\b(unsigned long long|size_t|uint64_t|long long|__int64)(\s+)((?:\w+\s*,\s*)*)%s\s*;'%n,lambda m:(f'{m[1]} {m[3].rstrip().rstrip(",")}; ' if m[3] else '')+f'unsigned long long {n} : 63; unsigned long long {o} : 1;',s)
        # init lists
        def il(m):
            v=int(m[1],16); return f'{n}({v}), {o}(1)'
        s=re.sub(r'\b%s\(\s*%s\s*\)'%(n,H),il,s)
        def il2(m): return f'{n}({m[1]}), {o}(1)'
        s=re.sub(r'\b%s\(\s*0x8000000000000000[uUlL]*\s*\|\s*([^()]+|\([^()]*\))\)'%n,il2,s)
        def st(m):
            v=int(m[2],16); p=m[1]
            return f'{p}{n} = {v}; {p}{o} = 1' if mode else f'{p}{o} = 1; {p}{n} = {v}'
        P=r'((?:[\w\]\[]+(?:\.|->))*)'
        s=re.sub(P+r'\b%s\s*=\s*%s(?=\s*;)'%(n,H),st,s)
        s=re.sub(P+r'\b%s\s*=\s*0x8000000000000000[uUlL]*\s*\|\s*([^;]+)(?=;)'%n,lambda m:f'{m[1]}{n} = {m[2]}; {m[1]}{o} = 1' if mode else f'{m[1]}{o} = 1; {m[1]}{n} = {m[2]}',s)
        s=re.sub(P+r'\b%s\s*&=\s*0x8000000000000000[uUlL]*'%n,lambda m:f'{m[1]}{n} = 0',s)
        s=re.sub(P+r'\b%s\s*&\s*0x7FFFFFFFFFFFFFFF[uUlL]*'%n,lambda m:f'{m[1]}{n}',s,flags=re.I)
        s=re.sub(P+r'\b%s\s*&\s*0x8000000000000000[uUlL]*'%n,lambda m:f'{m[1]}{o}',s)
        s=re.sub(P+r'\b%s\s*<\s*0\b'%n,lambda m:f'{m[1]}{o}',s)
        s=re.sub(P+r'\b%s\s*>=\s*0\b'%n,lambda m:f'!{m[1]}{o}',s)
    return s
def work(v):
    if os.path.exists('/root/s/perm/STOPB'): return None
    from perm import evalb,Target,markers,final
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'{R}/queue/claimed/{v}.json'): return dict(va=v,skip=1)
    srcs=[(n,p) for n,p in (('best',f'{R}/queue/attempted/{v}/best.cpp'),('mem',f'{R}/work/{v}/mem.cpp'),('cal',f'{R}/work/{v}/cal.cpp'),('pfx',f'{R}/work/{v}/pfx.cpp')) if os.path.exists(p)]
    if not srcs: return dict(va=v,skip=2)
    d=f'/root/s/perm/w/b{v}'; os.makedirs(d,exist_ok=True)
    try:
        TT=Target('0x'+v); T=[];N=[]
        for n,p in srcs:
            t=open(p,errors='replace').read().replace('\r',''); T.append(t);N.append(n)
            for m in(0,1):
                c=conv(t,m)
                if c and c!=t and c not in T: T.append(c);N.append(n+'_bf%d'%m)
        if not any('_bf' in n for n in N): return dict(va=v,n=0)
        open(d+'/b.cpp','w').write(T[0]); dr=markers(d+'/b.cpp'); sc=evalb(TT,d,T,dr)
        b=min(s for s,n in zip(sc,N) if '_bf' not in n); k=min((i for i in range(len(N)) if '_bf' in N[i]),key=lambda i:sc[i])
        r=dict(va=v,b0=b,best=sc[k],how=N[k])
        if sc[k]<9999:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/bf.cpp','w').write(T[k])
            if sc[k]<=0.05: f=final(v,T[k]); r['res']=' '.join([f[0]]+f[1][:2])[:300]
        return r
    except (Exception,SystemExit) as e: return dict(va=v,err=repr(e)[:150])
    finally: shutil.rmtree(d,ignore_errors=True)
if __name__=='__main__':
    out,pr,lf=sys.argv[1:4]; L=open(lf).read().split()
    with mp.Pool(int(pr),maxtasksperchild=30) as p, open(out,'w') as f:
        for r in p.imap_unordered(work,list(dict.fromkeys(L))):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
