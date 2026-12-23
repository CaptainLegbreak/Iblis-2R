# twin.py OUT N PROCS PAIRFILE("VA TWIN" lines): port + numeric fit + perm
import sys,os,json,random,time,re,subprocess
sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
def nums(x): return [int(n,0) for n in re.findall(r'0x[0-9a-f]+|(?<![\w])\d+\b',x)]
def lits(n): return r'(?<![\w.])(?:0[xX]0*%X|%d)(?:[uU]?[lL]{0,2})?(?![\w.])'%(n,n)
def pairs(P,T,src,obj,dr):
    """(ours,orig) numbers of aligned instructions with the same shape"""
    import difflib
    from score import Obj,find,lst,shape
    o=Obj(obj); f=find(o,dr[0],T.k)
    if not f: return set(),[]
    sec,a,b=o.extent(f); L=lst(sec['data'][a:b],0); A=[x[1] for x in L]; B=T.T
    m=lambda t: re.sub(r'0x[0-9a-f]+|(?<![\w])\d+\b','N',shape(t))
    out=set()
    for op,i,j,k,l in difflib.SequenceMatcher(None,[m(t) for t in A],[m(t) for t in B],autojunk=False).get_opcodes():
        if op!='equal': continue
        for x,y in zip(A[i:j],B[k:l]):
            u,v=nums(x),nums(y)
            if len(u)==len(v): out|={(p,q) for p,q in zip(u,v) if p!=q}
    return out
def cands(s,prs,va):
    code=lambda i: '//' not in s[s.rfind('\n',0,i)+1:i]
    out=[]
    for a,b in sorted(prs):
        for x,y in ((a,b),):
            for m in re.finditer(lits(x),s,re.I):
                if code(m.start()): out.append(s[:m.start()]+('0x%X'%y if y>9 else str(y))+s[m.end():])
        # signed immediates
        if a>0x7fffffff or b>0x7fffffff: 
            for bits in (32,64):
                sa=a-(1<<bits) if a>>(bits-1)==1 else a; sb=b-(1<<bits) if b>>(bits-1)==1 else b
                if sa!=a or sb!=b:
                    for m in re.finditer(r'(?<![\w.])%s(?![\w.])'%re.escape(str(sa)),s): out.append(s[:m.start()]+str(sb)+s[m.end():])
    dl={b-a for a,b in prs if abs(b-a)<0x4000}
    for m in re.finditer(r'\b(?:char|unsigned char)\s+\w+\s*\[([^\]]+)\]\s*;',s):
        for d in sorted(dl,key=abs)[:12]:
            try: z=eval(re.sub(r'(?<=[0-9a-fA-F])[uUlL]+','',m[1]),{})
            except Exception: continue
            if z+d<0: continue
            out.append(s[:m.start()]+s[m.end():] if z+d==0 else s[:m.start(1)]+'0x%X'%(z+d)+s[m.end(1):])
    for m in re.finditer(r'\n([ \t]+)(?!char|virtual|static|//|return|\w+\()([\w:<>*& ]+?[ *&])(\w+)(\[[^\]]*\])?;',s):
        st=s[:m.start()]; k=max(st.rfind('\nstruct '),st.rfind('\nclass '),st.rfind('\nunion '))
        if k<0 or '\n}' in st[k:]: continue
        for d in sorted(x for x in dl if x>0)[:8]: out.append(s[:m.start()]+'\n%schar pad%d[0x%X];'%(m[1],m.start(),d)+s[m.start():])
    r=[];z=set()
    for c in out:
        if c not in z: z.add(c); r.append(c)
    return r
def work(a):
    va,tw,n=a
    if os.path.exists('/root/s/perm/STOP'): return None
    import perm; from perm import evalb,R,Target,markers,final
    if any(os.path.isdir(f'{R}/queue/{q}/{va}') for q in('matched','submitted')) or os.path.exists(f'{R}/queue/claimed/{va}.json'): return dict(va=va,skip=1)
    try:
        t0=time.time(); os.makedirs(f'{R}/work/{va}',exist_ok=True)
        subprocess.run(['python3',f'{R}/contrib/families/near/nport.py',va,tw],capture_output=True,cwd=R)
        p=f'{R}/work/{va}/n0.cpp'
        if not os.path.exists(p): return dict(va=va,tw=tw,err='nport')
        s=open(p,errors='replace').read(); T=Target('0x'+va); d=f'/root/s/perm/w/t{va}'; os.makedirs(d,exist_ok=True)
        open(d+'/v0.cpp','w').write(s)
        try: dr=markers(d+'/v0.cpp')
        except SystemExit: return dict(va=va,tw=tw,err='markers')
        b0=best=evalb(T,d,[s],dr)[0]; tr=1
        for rnd in range(14):
            if best>=9999 or best==0: break
            evalb(T,d,[s],dr); c=cands(s,pairs(perm,T,d+'/v0.cpp',d+'/v0.obj',dr),va)[:160]
            if not c: break
            sc=evalb(T,d,c,dr); tr+=len(c); k=min(range(len(c)),key=lambda i:sc[i])
            if sc[k]>=best: break
            best,s=sc[k],c[k]
        open(f'{R}/work/{va}/n1.cpp','w').write(s); bn=best
        import shutil; shutil.rmtree(d,ignore_errors=True)
        if best==0:
            st,pr=final(va,s)
            if st in('EQUAL','INCONSISTENT'):
                open(f'{R}/work/{va}/permok.cpp','w').write(s); return dict(va=va,tw=tw,b0=b0,best=0,tries=tr,res=st+' num '+' '.join(pr[1:3])[:300],t=round(time.time()-t0))
        if best<9999 and best<=float(os.environ.get('MAXC','14')):
            random.seed(int(va,16)); r=perm.run(va,s,n); return dict(va=va,tw=tw,b0=b0,num=bn,best=r[2],tries=tr+r[3],res=r[4],t=round(time.time()-t0))
        return dict(va=va,tw=tw,b0=b0,num=bn,best=best,tries=tr,res=None,t=round(time.time()-t0))
    except Exception as e: return dict(va=va,tw=tw,err=repr(e)[:200])
if __name__=='__main__':
    out,n,pr,lf=sys.argv[1:5]; done=set()
    if os.path.exists(out): done={json.loads(l)['va'] for l in open(out)}
    L=[l.split()[:2]+[int(n)] for l in open(lf) if l.strip()]; L=[x for x in L if x[0] not in done]
    with mp.Pool(int(pr),maxtasksperchild=20) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
