# the natural form: plain kind, one init-list constructor for every member, Create<T> with references.
from mk import *
from nm import *
from fx import nat
import fin,evs,time
REF='''// Allocates an object and constructs it; the arguments are taken by reference, as a variadic helper takes them.
template <class T>
__forceinline T* Create(struct ClassInfo* const& pClass, const char* const& szName, void* const& pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
}

'''
G1="// One reflected member."
AO=['        void* pMemory = AllocateObject(sizeof(T), 8);\n        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;\n','    void* pMemory = AllocateObject(sizeof(T), 8);\n    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;\n']
def nx(s,first=0,ctor=1):
    """s: chained source. first: AddFirst through Create too; ctor 1: followers use the first's constructor with the list flag in the kind"""
    s=nat(s)
    s=re.sub(r'    __assume\(pClass != 0\);[^\n]*\n','',s)
    s=s.replace(G1,REF+G1,1)
    for i,k in enumerate(AO):
        assert k in s or 'Add<' not in s,i
        if i==0 or first: s=s.replace(k,k[:4 if i else 8]+'MemberInfo* pMember = Create<T>(pClass, szName, pValue);\n')
    # the condition on the function stays: it folds away and sets the order of the two stores
    if ctor==1:
        s=re.sub(r': MemberInfo\((?:\(int\))?(0x[0-9A-F]+), (true|false), pClass',lambda m: ': MemberInfo(%s, pClass'%('(int)0x%X'%(int(m.group(1),16)|0x80000000) if m.group(2)=='true' else m.group(1)),s)
    return s
def dropfol(s):
    s=re.sub(r'    // The same for a member that follows another\.\n','',s)
    return re.sub(r'    __forceinline MemberInfo\(int nKindIn, bool bList.*?\n    \}\n\n?','',s,flags=re.S)
def run(V,srcs,save='nx',show=900,top=8):
    import os; os.makedirs(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X'%V,exist_ok=True)
    D={}
    for n,t in srcs: D.setdefault(t,n)
    L=[(n,t) for t,n in D.items()]; T=time.time(); O=mass.orig(V); C=evs.E.safe(V,[t for _,t in L]); R=sorted((mass.diff(O,c),n,i) for i,(c,(n,_)) in enumerate(zip(C,L)))
    print('%X'%V,len(L),round(time.time()-T,1)); [print(r[:2]) for r in R[:top]]; open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X/%s.cpp'%(V,save),'w').write(L[R[0][2]][1]); print(mass.sdiff(O,C[R[0][2]])[:show]); return R,L
def allo(b,N=4):
    for o in itertools.chain.from_iterable(itertools.combinations(['-e','-k','-s','-f'],r) for r in range(N)):
        for w in (0,1):
            try: s=chain(b(o,w))
            except (AssertionError,ValueError) as e: continue
            for f in (0,1):
                for c in (0,1): yield (''.join(o)+'w%d f%d c%d'%(w,f,c),nx(s,f,c))
