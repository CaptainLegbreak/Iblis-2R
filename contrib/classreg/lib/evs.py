# evolve the two MemberInfo constructors inside a finished fluent source: evs(V, src, secs, seed)
import sys
_a=sys.argv; sys.argv=['x','140F8CAB0','1','1']
import evall as E
sys.argv=_a
import random,time,re,mass,xt
XK=[k for k in xt.X if k not in ('none','kind2','kind3','idx2','v2','t2','c2','t3','k3','k4','mid')]
FC=(0,0,1,2,3)
ONE=0
KT=1
def one(s):
    # every member goes through the constructor with the list flag
    f=lambda m: ': MemberInfo(0x%X, %s, pClass'%(int(m.group(1),16)&0x7FFFFFFF,'true' if int(m.group(1),16)>>31 else 'false')
    s=re.sub(r': MemberInfo\((?:\(int\))?(0x[0-9A-F]+), pClass',f,s); assert 'bool bList, ClassInfo* pClassIn' in s or 1
    return s
def split(s):
    i=s.index('    __forceinline MemberInfo(int nKindIn, ClassInfo*'); j=min(x for x in (s.find(e,i) for e in ('    // Joins','    template <class T>','    MemberInfo* sub_','    // Names the cat')) if x>0)
    return s[:i],s[j:],'bool bList, ClassInfo* pClassIn' in s[i:j]
def mk1(p,G):
    a,z,fol=p; g1,g2,kb=G[:3]; x,f1,f2=G[3] if len(G)>3 else ((),0,0)
    m=E.ctor(g2,1,KT,kb) if ONE else E.ctor(g1,0,KT,kb)+('    // The same for a member that follows another.\n'+E.ctor(g2,1,KT,kb) if fol else '')
    a=re.sub(r'struct Kind\n\{.*?\n\};\n','struct Kind\n{\n    unsigned int nValue;\n\n    Kind() {}\n    Kind(int n) : nValue(n) {}\n    void Set(int nKind, bool bList) { %s }\n    Kind(int nKind, bool bList) { Set(nKind, bList); }\n};\n'%E.KB[kb],a,flags=re.S)
    if KT: a=a.replace('    int nKind;                          // 0x08\n','    Kind tKind;                         // 0x08\n')
    if KT: a=re.sub(r'    void SetKind\(int nKindIn, bool bList\)\n    \{\n.*?\n    \}\n\n','',a,flags=re.S)
    if KT and 'struct Kind\n' not in a: a=a.replace('// One reflected member.','struct Kind\n{\n    unsigned int nValue;\n\n    Kind() {}\n    Kind(int n) : nValue(n) {}\n    void Set(int nKind, bool bList) { %s }\n    Kind(int nKind, bool bList) { Set(nKind, bList); }\n};\n\n// One reflected member.'%E.KB[kb],1)
    s=a+m+'\n'+z
    k=s.index("// Adds a class's first member."); A,Z=s[:k],s[k:]
    def f(t,i,ind):
        if not i: return t
        y=ind+E.MM+ind+E.MI.strip()+'\n'; return t.replace(y,ind+E.MM+ind+E.f2_(i))
    s=f(A,f2,'        ')+f(Z,f1,'    ')
    for k in x:
        try: r=xt.X[k](s)
        except Exception: r=None
        s=xt.post(k,r) if r else s
    return s
def starts(V):
    import glob,pickle; r=[]
    for f in glob.glob(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/ev_%X_*.pkl'%V): r+=pickle.load(open(f,'rb'))
    r.sort(key=lambda x:x[0]); return [x[1] for x in r[:40]]
def evs(V,srcs,T,seed,save='es',start=()):
    random.seed(seed); P=[split(s) for s in (srcs if isinstance(srcs,list) else [srcs])]; O=mass.orig(V); pop=[]; seen=set(); t=time.time(); n=0
    def rnd(): return (random.randrange(len(P)),(E.rg() if random.random()<.8 else E.D1,E.rg() if random.random()<.5 else E.D2,random.randrange(4),(tuple(random.sample(XK,random.choice([0,1,1,2]))),random.choice(FC),random.choice(FC))))
    def mut(x):
        k,(a,b,c)=x[0],x[1][:3]; e=list(x[1][3]) if len(x[1])>3 else [(),0,0]
        for _ in range(random.choice([1,1,2])):
            r=random.random()
            if r<.25:
                q=random.randrange(4)
                if q<2: e[0]=tuple(set(e[0])^{random.choice(XK)})
                else: e[q-1]=random.choice(FC)
                continue
            r=random.random()
            if r<.45 and not ONE: a=E.mg(a)
            elif r<.9: b=E.mg(b)
            elif r<.95: c=random.randrange(4)
            else: k=random.randrange(len(P))
        return k,(a,b,c,tuple(e))
    while time.time()-t<T:
        S=[];H=[]
        for g in start: s=mk1(P[g[0]],g[1]); seen.add(hash(s)); S.append(s); H.append(g)
        start=()
        while len(S)<160:
            g=rnd() if len(pop)<30 or random.random()<.15 else mut(random.choice(pop[:30])[1]); s=mk1(P[g[0]],g[1])
            if hash(s) in seen: continue
            seen.add(hash(s)); S.append(s); H.append(g)
        n+=len(S)
        for c,s,g in zip(E.safe(V,S),S,H): pop.append((mass.diff(O,c),g,s))
        pop.sort(key=lambda x:x[0]); 
        ct={}; q=[]
        for x in pop:
            ct[x[0]]=ct.get(x[0],0)+1
            if ct[x[0]]<=12: q.append(x)
        pop=q[:80]
        if pop[0][0]==0: break
    sh=lambda g:'ini '+' '.join(f for f in E.F if f in g[0])+' | '+' '.join(f for f in g[1] if f not in g[0])+' %d %d'%g[2:]
    print(n,time.time()-t,[(x[0],x[1][0],sh(x[1][1][0]),sh(x[1][1][1]),x[1][1][2:]) for x in pop[:3]])
    print(repr([x[1] for x in pop[:2]]))
    import pickle; pickle.dump([x[:2] for x in pop[:12]],open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/ev_%X_%s.pkl'%(V,save),'wb'))
    p=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X/%s.cpp'%(V,save)
    try: old=mass.diff(O,mass.code(V,[open(p).read()])[0])
    except Exception: old=1e9
    if pop[0][0]<=old: open(p,'w').write(pop[0][2])
    return pop
