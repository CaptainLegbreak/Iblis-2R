"""togsweep.py OUT PROCS LIST : c++17, memset-free, noalias and callee-copy combinations of every near miss; one pass"""
import sys,os,json,re,shutil; sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
R='/home/claude/iblis-2r'
def std(s): return re.sub(r'(?m)^// iblis: std:c\+\+17\n','',s) if 'std:c++17' in s else '// iblis: std:c++17\n'+s
DE=re.compile(r'(?m)^((?:extern\s+)?(?!return\b|typedef\b|static\b|template\b|using\b|extern\s+"C")[\w:\*&<> ]+?[\s\*&]\w+\([^;{}]*\)\s*;[^\S\n]*//[^\n]*0x0*14[0-9A-Fa-f]{7}\b)')
def noal(s): return DE.sub(lambda m:m[0] if 'noalias' in m[0] else '__declspec(noalias) '+re.sub(r'^extern\s+','',m[1]),s)
def work(v):
    if os.path.exists('/root/s/perm/STOPB'): return None
    from perm import evalb,Target,markers,final
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'{R}/queue/claimed/{v}.json'): return dict(va=v,skip=1)
    srcs=[(n,p) for n,p in (('best',f'{R}/queue/attempted/{v}/best.cpp'),('mem',f'{R}/work/{v}/mem.cpp'),('cal',f'{R}/work/{v}/cal.cpp'),('cal2',f'{R}/work/{v}/cal2.cpp'),('pfx',f'{R}/work/{v}/pfx.cpp'),('bf',f'{R}/work/{v}/bf.cpp'),('perm',f'{R}/work/{v}/permbest.cpp')) if os.path.exists(p)]
    if not srcs: return dict(va=v,skip=2)
    d=f'/root/s/perm/w/t{v}'; os.makedirs(d,exist_ok=True)
    try:
        TT=Target('0x'+v); T=[];N=[]
        for n,p in srcs:
            t=open(p,errors='replace').read().replace('\r','')
            for m,c in (('',t),('17',std(t)),('na',noal(t)),('17na',std(noal(t)))):
                if c not in T: T.append(c);N.append(n+'_'+m)
        open(d+'/b.cpp','w').write(T[0]); dr=markers(d+'/b.cpp'); sc=evalb(TT,d,T,dr)
        b=min(s for s,n in zip(sc,N) if n[-1]=='_'); k=min(range(len(N)),key=lambda i:sc[i])
        r=dict(va=v,b0=b,best=sc[k],how=N[k])
        if sc[k]<b:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/tog.cpp','w').write(T[k])
            if sc[k]<=0.05: f=final(v,T[k]); r['res']=' '.join([f[0]]+f[1][:2])[:300]
        return r
    except (Exception,SystemExit) as e: return dict(va=v,err=repr(e)[:150])
    finally: shutil.rmtree(d,ignore_errors=True)
if __name__=='__main__':
    out,pr,lf=sys.argv[1:4]; done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set(); L=[v for v in dict.fromkeys(open(lf).read().split()) if v not in done and v!='-']
    with mp.Pool(int(pr),maxtasksperchild=30) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
