import sys,re,time,random,os,collections
TGS=sys.argv[1].split(','); TT=float(sys.argv[2]); SEED=int(sys.argv[3]); sys.argv=['x','']
import newf,mass; from newf import FM,OP,HP,NC,MM,MI
from auto import gen,OPT
sys.argv=['x','1','1','140F8CAB0']
from first import F,ST
FO=eval(os.environ.get('FO','(0,0,1,2,3)'))
random.seed(SEED)
IN=dict(VT='pVtbl(g_00000001417320E0)',K='tKind(nKindIn)',v='pValue(pValueIn)',t='pTraits(pTraitsIn)',c='pClass(pClassIn)',i='tIndex(-1)',n='szName(szNameIn)',cat='szCategory(pClassIn ? pClassIn->szCategory : 0)')
KI=['nKindIn | 0x80000000 : nKindIn']
KB=['if (bList) nValue = nKind | 0x80000000; else nValue = nKind;','nValue = nKind; if (bList) nValue |= 0x80000000;','nValue = nKind | 0x80000000; if (!bList) nValue = nKind;','nValue = bList ? nKind | 0x80000000 : nKind;']
TX={}
for v in TGS:
    OPT[:]=['-e']; s,_=gen(int(v,16),int(os.environ.get('W','0')))
    i=s.index('    __forceinline MemberInfo(int nKindIn, ClassInfo*'); j=min(x for x in (s.find(e,i) for e in ('    // Joins','    template <class T>','    MemberInfo* sub_')) if x>0)
    TX[v]=(s[:i],s[j:],'    // The same for a' in s[i:j])
O={v:mass.orig(int(v,16)) for v in TGS}
def ctor(g,fol,kt,kb):
    ini,o,cut,iv=g
    ps='int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn' if fol else 'int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn'
    ar=re.sub(r'(?:const )?\w+\*? (\w+)',r'\1',ps); st=dict(ST); st['i']=['tIndex.nValue = -1;','tIndex = Guid(-1);'][iv]; I=dict(IN)
    fn='Attach%d'%fol
    if kt: st['K']='tKind.Set(nKindIn, bList);' if fol else 'tKind.nValue = nKindIn;'; I['K']='tKind(nKindIn, bList)' if fol else 'tKind(nKindIn)'
    else:
        st['K']=(['SetKind(nKindIn, bList);'] )[0] if fol else 'nKind = nKindIn;'; I['K']='nKind(bList ? nKindIn | 0x80000000 : nKindIn)' if fol else 'nKind(nKindIn)'
    l=[I[f] for f in F if f in ini]; b=[f for f in o if f not in ini]
    c='    __forceinline MemberInfo(%s)%s\n    {\n'%(ps,(' : '+', '.join(l)) if l else '')+''.join('        %s\n'%st[f] for f in b[:cut])
    if b[cut:]: c+='        %s(%s);\n    }\n    __forceinline void %s(%s)\n    {\n'%(fn,ar,fn,ps)+''.join('        %s\n'%st[f] for f in b[cut:])
    return c+'    }\n'
def build(v,G):
    a,z,fol=TX[v]; g1,g2,kt,kb,f1,f2,hd=G
    if kt:
        a=a.replace('    int nKind;                          // 0x08\n','    Kind tKind;                         // 0x08\n').replace('// One reflected member.','struct Kind { unsigned int nValue; Kind() {} Kind(int n) : nValue(n) {} Kind(int nKind, bool bList) { %s } void Set(int nKind, bool bList) { %s } };\n// One reflected member.'%(KB[kb],KB[kb]))
    m=ctor(g1,0,kt,kb)+(ctor(g2,1,kt,kb) if fol else '')
    m='' if 0 else m
    if not kt and fol and 'void SetKind' not in a: m='    void SetKind(int k, bool bList) { %s }\n'%KB[kb].replace('nValue','nKind').replace('= nKind |','= k |').replace('= nKind;','= k;').replace('? nKind |','? k |').replace(': nKind;',': k;')+m
    if not kt: a=re.sub(r'    void SetKind\(int nKindIn, bool bList\)\n    \{\n.*?\n    \}\n\n','',a,flags=re.S)
    if kt: a=re.sub(r'    void SetKind\(int nKindIn, bool bList\)\n    \{\n.*?\n    \}\n\n','',a,flags=re.S)
    if not kt and fol and 'void SetKind' not in m: m='    void SetKind(int k, bool bList) { %s }\n'%KB[kb].replace('nValue','nKind').replace('= nKind |','= k |').replace('= nKind;','= k;').replace('? nKind |','? k |').replace(': nKind;',': k;')+m
    s=a+m+'\n'+z
    if hd: s=re.sub(r'ClassInfo\* pClass = NewClassInfo\(\);','struct { ClassInfo* v; } tC = { NewClassInfo() }; ClassInfo* const pClass = tC.v;',s) if hd==2 else HOLD(s,v)
    k=s.index("// Adds a class's first member."); A,Z=s[:k],s[k:]
    def f(t,fm,ind):
        if fm is None: return t
        x=ind+MM+ind+MI.strip()+'\n'
        return t.replace(x,ind+MM+ind+fm)
    return f(A,f2_(f2),'        ')+f(Z,f2_(f1),'    ')
FL=[None]+[dict(FM)[k] for k in ('ifnelse','pre0','mem')]
def f2_(i): return FL[i]
def HOLD(s,v):
    m=re.search(r'ClassInfo\* sub_%016X\(char\* pObject\)\n\{\n'%int(v,16),s); h,b=s[:m.start()],s[m.start():]
    b=b.replace('ClassInfo* pClass = NewClassInfo();','@@'); b=re.sub(r'(?<!->)\bpClass\b','t.v',b).replace('@@','Holder<ClassInfo*> t = { NewClassInfo() };')
    return h+'\ntemplate <class T> struct Holder { T v; };\n'+b
def rnorm(c):
    return [re.sub(r'\b(r(si|di|bx|bp|1[2-5])|e(si|di|bx|bp)|r1[2-5]d)\b','R',x) for x in c]
if os.environ.get('RN'):
    _d=mass.diff; _m0=mass
    class _M:
        def __getattr__(s,k): return getattr(_m0,k)
        def diff(s,a,b): d=_d(a,b); return 0 if d==0 else 3*_d(rnorm(a),rnorm(b))+(d+9)//10
    mass=_M()
def safe(v,L):
    from concurrent.futures import ThreadPoolExecutor
    def o(k):
        try: return mass.code(v,L[k:k+50],per=50)
        except SystemExit:
            r=[]
            for m in range(k,min(k+50,len(L)),10):
                try: r+=mass.code(v,L[m:m+10])
                except SystemExit:
                    for x in L[m:m+10]:
                        try: r+=mass.code(v,[x])
                        except SystemExit: r.append([])
            return r
    with ThreadPoolExecutor(4) as ex: return sum(ex.map(o,range(0,len(L),50)),[])
D1=({'VT','K','v','t','c','i','n','cat'},list(F),9,0); D2=(set(),'VT v K n t c i cat'.split(),9,0)
def rg(): return ({f for f in F if random.random()<random.choice([0,.4,.9])},random.sample(F,8),random.choice([9,9,3,4]),random.randrange(2))
def mg(g):
    i,o,c,v=set(g[0]),list(g[1]),g[2],g[3]; r=random.random()
    if r<.5: x=o.pop(random.randrange(8)); o.insert(random.randrange(8),x)
    elif r<.85: i^={random.choice(F)}
    elif r<.93: c=random.choice([9,1,2,3,4,5])
    else: v^=1
    return (i,o,c,v)
def mut(G):
    G=list(G)
    for _ in range(random.choice([1,1,2,3])):
        r=random.random()
        if r<.35: G[0]=mg(G[0])
        elif r<.7: G[1]=mg(G[1])
        elif r<.78: G[2]^=1
        elif r<.85: G[3]=random.randrange(4)
        elif r<.9: G[4]=random.choice(FO)
        elif r<.95: G[5]=random.choice(FO)
        else: G[6]=random.randrange(2)
    return tuple(G)
def rnd():
    return (rg() if random.random()<.7 else D1,rg() if random.random()<.7 else D2,random.randrange(2),random.randrange(4),random.choice(FO),random.choice(FO),random.choice([0,0,1]))
if __name__=='__main__':
    sys.modules['evall']=sys.modules['__main__']; import xt
    XK=[k for k in xt.X if k not in ('none','kind2','kind3','idx2','v2','t2','c2','t3','k3','k4','mid')]; B0=build; M0=mut; R0=rnd
    def build(v,G):
        s=B0(v,G[:7])
        for k in G[7]:
            r=xt.X[k](s); s=xt.post(k,r) if r else s
        return s
    def mut(G):
        x=set(G[7]); q=random.random()
        if q<.35: x^={random.choice(XK)}
        elif q<.45: x=set()
        return (M0(G[:7]) if q>.2 else G[:7])+(tuple(sorted(x)),)
    def rnd(): return R0()+(tuple(sorted(random.sample(XK,random.choice([0,1,1,2])))),)
    t=time.time(); pop=[]; seen=set(); n=0
    if os.environ.get('SD'):
        import pickle
        for x in pickle.load(open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/ea_%s.pkl'%'_'.join(TGS),'rb'))[:40]: pop.append((x[0],x[1],x[2],[build(v,x[2]) for v in TGS]))
    while time.time()-t<TT:
        S=[];H=[]
        while len(S)<200//len(TGS):
            G=(D1,D2,random.randrange(2),random.randrange(4),0,0,0,('assume',)) if n==0 and len(S)<8 else rnd() if not pop or random.random()<.15 else mut(random.choice(pop[:30])[2])
            s=[build(v,G) for v in TGS]
            if hash(s[0]) in seen: 
                if n==0 and len(S)<8: S.append(s);H.append(G)
                continue
            seen.add(hash(s[0])); S.append(s); H.append(G)
        n+=len(S); R=[[mass.diff(O[v],c) for c in safe(int(v,16),[s[k] for s in S])] for k,v in enumerate(TGS)]
        pop+=[(sum(r),r,G,s) for r,G,s in zip(zip(*R),H,S)]; pop.sort(key=lambda x:x[0]); q=[]; ct=collections.Counter()
        for x in pop:
            ct[x[0]]+=1
            if ct[x[0]]<=12: q.append(x)
        pop=q[:80]
        if pop[0][0]==0: break
    print(n)
    for r,rr,G,s in pop[:5]:
        sh=lambda g:'ini '+' '.join(f for f in F if f in g[0])+' | '+' '.join(f for f in g[1] if f not in g[0])+' %d %d'%g[2:]
        print(r,rr,sh(G[0]),'//',sh(G[1]),G[2:])
    for v,s in zip(TGS,pop[0][3]): open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%s/ea.cpp'%v,'w').write(s)
    import pickle; pickle.dump([(x[0],x[1],x[2]) for x in pop],open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/ea_%s.pkl'%'_'.join(TGS),'wb'))
