# sweep6.py OUT PROCS LIST: whole-file toggles, all subsets up to 3: volatile members off/on, null check in operator new, constructors as bodies / init lists / member initialisers, forceinline on/off
import sys,os,re,json,time,itertools
sys.path.insert(0,'/root/s/perm')
def volatile_off(t): return re.sub(r'(?m)^(\s+)(volatile (?:unsigned )?(?:long|int)|(?:unsigned )?(?:long|int) volatile)( \w+;)',lambda m:m[1]+m[2].replace('volatile','').strip()+m[3],t)
def volatile_on(t):
    n=set(re.findall(r'_Interlocked\w+\(\s*(?:\([^()]*\)\s*)?&(?:\w+(?:->|\.))*(\w+)',t))
    for x in n: t=re.sub(r'(?m)^(\s+)((?:unsigned )?(?:long|int)) (%s;)'%x,r'\1\2 volatile \3',t)
    return t
def newnull(t): return re.sub(r'(operator new\(\s*(?:size_t|unsigned long long)[^)]*\)\s*(?:noexcept|throw\(\))?\s*)\{\s*return ([^;{}]+);\s*\}',r'\1{ void* pNew = \2; if (!pNew) return nullptr; return pNew; }',t)
CT=re.compile(r'(?m)^(\s+)((?:__forceinline |inline |explicit )*)(\w+)\(([^()]*)\)\s*:\s*((?:\w+\([^(){};]*\),?\s*)+)\{\s*\}')
def body(t):
    def f(m):
        it=re.findall(r'(\w+)\(([^(){};]*)\)',m[5])
        if any(a[0].isupper() for a,b in it): return m[0]
        return f"{m[1]}{m[2]}{m[3]}({m[4]}) {{ "+' '.join(f'{a} = {b or 0};' for a,b in it)+" }"
    return CT.sub(f,t)
def initl(t):
    def f(m):
        L=re.findall(r'(\w+) = ([^;{}]+);',m[5])
        if ''.join(m[5].split())!=''.join(''.join(f'{a} = {b};'.split()) for a,b in L) or len({a for a,b in L})!=len(L): return m[0]
        return f"{m[1]}{m[2]}{m[3]}({m[4]}) : "+', '.join(f'{a}({b})' for a,b in L)+" {}"
    return re.sub(r'(?m)^(\s+)((?:__forceinline |inline |explicit )*)([A-Z]\w+)\(([^()]*)\)\s*\{((?:\s*\w+ = [^;{}]+;)+)\s*\}',f,t)
def nsdmi(t):
    # default constructor with constant initialisers -> member initialisers, one struct at a time (all)
    def st(m):
        s=m[0]; n=m[1]; c=re.search(r'(?m)^\s+(?:__forceinline |inline )*%s\(\)\s*:\s*((?:\w+\((?:nullptr|0|false|true|-?\d+)?\),?\s*)+)\{\s*\}\n?'%re.escape(n),s)
        if not c: return s
        o=s.replace(c[0],'')
        if re.search(r'\b%s\('%re.escape(n),o): return s
        for a,b in re.findall(r'(\w+)\((\w*|-?\d+)\)',c[1]):
            o,k=re.subn(r'(?m)^(\s+[^\n(){}=]*?\b%s)(\s*;)'%a,lambda q:q[1]+' = '+(b or '{}')+q[2],o,1)
            if not k: return s
        return o
    return re.sub(r'(?ms)^struct (\w+)[^\n;{]*\n\{.*?^\};',st,t)
def fi(t): return re.sub(r'(?m)^(    )(?!__forceinline|static|virtual|template|return|else|new|delete)((?:explicit |inline )*[\w:<>*& ]*\w+\([^;{}]*\)(?: const)?(?:\s*:[^{};]*)?\s*\{)',r'\1__forceinline \2',t)
def nofi(t): return t.replace('__forceinline ','inline ').replace('static inline','static inline').replace('inline inline','inline')
G=dict(voff=volatile_off,von=volatile_on,newnull=newnull,body=body,init=initl,nsdmi=nsdmi,fi=fi,nofi=nofi)
def variants(t):
    seen={t}; o=[]
    for r in(1,2,3):
        for c in itertools.combinations(G,r):
            x=t
            try:
                ok=True
                for k in c:
                    y=G[k](x)
                    if y==x: ok=False; break
                    x=y
            except Exception: continue
            if ok and x not in seen: seen.add(x); o.append(('+'.join(c),x))
    return o
def one(va):
    os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r'); t0=time.time()
    try:
        import perm
        q=f'queue/attempted/{va}/best.cpp'
        if not os.path.exists(q): return {'va':va,'gone':1}
        S=[('b',open(q,errors='replace').read())]
        for k in '345':
            p=f'/root/s/perm/s{k}best/{va}.cpp'
            if os.path.exists(p): S.append((k,open(p).read()))
        S=S[:1]+S[-1:] if len(S)>1 else S
        X=[]
        for l,t in S: X+=[(l,t)]+[(l+' '+a,x) for a,x in variants(t)][:60]
        if len(X)<=len(S): return {'va':va,'n':0}
        T=perm.Target('0x'+va); d=f'/root/s/perm/w/s6{va}'; os.makedirs(d,exist_ok=True); b=d+'/base.cpp'; open(b,'w').write(S[0][1]); dr=perm.markers(b); R=[]
        for i in range(0,len(X),32):
            if time.time()-t0>50: break
            R+=[(s,l,x) for s,(l,x) in zip(perm.evalb(T,d,[y[1] for y in X[i:i+32]],dr),X[i:i+32])]
        b0=min(r[0] for r in R if ' ' not in r[1]); R.sort(key=lambda r:(r[0],r[1])); st='';pr=[]; best=R[0]
        for s,l,x in R:
            if s>.05: break
            st,pr=perm.final(va,x)
            if st in('EQUAL','INCONSISTENT'): best=(s,l,x); break
            st=''
        if best[0]<b0 or st: os.makedirs('/root/s/perm/s6best',exist_ok=True); open(f'/root/s/perm/s6best/{va}.cpp','w').write(best[2])
        return {'va':va,'b0':b0,'best':best[0],'lab':best[1],'n':len(R),'t':int(time.time()-t0),'st':st,'pr':pr}
    except Exception as e: return {'va':va,'err':repr(e)[:200]}
if __name__=='__main__':
    from multiprocessing import Pool
    out,pn,lf=sys.argv[1:4]
    done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in open(lf).read().split() if v not in done]
    with open(out,'a') as o, Pool(int(pn),maxtasksperchild=40) as p:
        for r in p.imap_unordered(one,L): o.write(json.dumps(r)+'\n'); o.flush()
