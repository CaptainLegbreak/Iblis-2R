# natural init-list constructor with a plain kind, every pair of small source variations: fx(V, srcs, secs, seed)
import re,random,time,mass,evs,xt
E=evs.E
C1='''    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), %s(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }
'''
def nat(s,plain=1):
    m=re.search(r'    __forceinline MemberInfo\(int nKindIn, ClassInfo\*.*?\n    \}\n(?:    __forceinline void Attach0.*?\n    \}\n)?',s,re.S)
    t=' tKind;' in s
    s=s.replace(m.group(0),C1%('tKind' if t and not plain else 'nKind'))
    if t and plain:
        s=s.replace('    Kind tKind;                         // 0x08\n','    int nKind;                          // 0x08\n')
        s=s.replace('tKind.Set(','SetKind(').replace('tKind.nValue','nKind')
        if 'SetKind(' in s and 'void SetKind' not in s: s=s.replace('    __forceinline MemberInfo(int nKindIn, ClassInfo*','    void SetKind(int nKindIn, bool bList)\n    {\n        nKind = nKindIn;\n        if (bList)\n            nKind |= 0x80000000;\n    }\n\n    __forceinline MemberInfo(int nKindIn, ClassInfo*',1)
        s=re.sub(r'struct Kind\n\{.*?\n\};\n\n?','',s,flags=re.S)
    return s
def app(s,x):
    for k in x:
        try: r=xt.X[k](s)
        except Exception: r=None
        if not r: return None
        s=xt.post(k,r)
    return s
def fx(V,L,T,seed,save='fx',maxn=3):
    random.seed(seed); O=mass.orig(V); t=time.time(); pop=[]; seen=set(); first=1
    while time.time()-t<T:
        S=[]; tries=0
        while len(S)<160 and tries<3000:
            tries+=1
            if first and tries<=len(L): n,s=L[tries-1]; g=(n,())
            elif len(pop)>8 and random.random()<.6:
                n,x=random.choice(pop[:15])[1]; x=set(x)^set(random.sample(evs.XK,random.choice((1,1,2)))); g=(n,tuple(sorted(x)))
            else: g=(random.choice(L)[0],tuple(random.sample(evs.XK,random.choice((1,1,2)))))
            if len(g[1])>maxn: continue
            q=app(dict(L)[g[0]],g[1])
            if not q or q in seen: continue
            seen.add(q); S.append((g,q))
        first=0
        if not S: break
        for c,(g,q) in zip(E.safe(V,[q for _,q in S]),S): pop.append((mass.diff(O,c),g,q))
        pop.sort(key=lambda r:r[0]); pop=pop[:60]
        if pop[0][0]==0: break
    print(len(seen),round(time.time()-t)); 
    for r in pop[:5]: print(r[:2])
    open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X/%s.cpp'%(V,save),'w').write(pop[0][2]); return pop
