import sys,os,random,time,re; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
T=float(sys.argv[1]); seed=int(sys.argv[2]); TG=sys.argv[3].split(','); sys.argv=['x']
from auto import gen,OPT
from vt import show
from concurrent.futures import ThreadPoolExecutor
OPT[:]=[]; 
def base(v):
    s,_=gen(int(v,16),0); i=s.index('    __forceinline MemberInfo(int nKindIn, ClassInfo*'); k=min(x for x in (s.find(e,i) for e in ('    // The same for a','    // Joins','    template <class T>','    MemberInfo* sub_')) if x>0); return s[:i],s[k:]
KD='''struct Kind
{
    unsigned int nValue;                // 0x00

    void Set(int nKind, bool bList)
    {
        nValue = nKind;
        if (bList)
            nValue |= 0x80000000;
    }
};

'''
def fx(b):
    if 'struct Kind' in b[0]: return b
    return b[0].replace('// One reflected member.',KD+'// One reflected member.').replace('    int nKind;                          // 0x08\n','    Kind tKind;                         // 0x08\n'),b[1]
B={v:fx(base(v)) for v in TG}
F='VT K v t c i n cat'.split()
IN=dict(VT='pVtbl(g_00000001417320E0)',v='pValue(pValueIn)',t='pTraits(pTraitsIn)',c='pClass(pClassIn)',i='tIndex(-1)',n='szName(szNameIn)',cat='szCategory(pClassIn ? pClassIn->szCategory : 0)',K='tKind(nKindIn)')
ST=dict(VT='pVtbl = g_00000001417320E0;',K='tKind.nValue = nKindIn;',v='pValue = pValueIn;',t='pTraits = pTraitsIn;',c='pClass = pClassIn;',i='tIndex.nValue = -1;',n='szName = szNameIn;',cat='szCategory = pClassIn ? pClassIn->szCategory : 0;')
SV=dict(K=['tKind.nValue = nKindIn;','tKind.Set(nKindIn, false);'],i=['tIndex.nValue = -1;','tIndex = Guid(-1);'])
def build(sp):
    ini,order,kv,iv=sp; out={}
    c='    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)\n'
    l=[IN[f] for f in F if f in ini]
    if l: c+='        : '+', '.join(l)+'\n'
    c+='    {\n'+''.join('        %s\n'%(SV['K'][kv] if f=='K' else SV['i'][iv] if f=='i' else ST[f]) for f in order if f not in ini)+'    }\n\n'
    for v in TG:
        s=B[v][0]+c+B[v][1]
        if 'K' in ini: s=s.replace('    unsigned int nValue;                // 0x00\n','    unsigned int nValue;                // 0x00\n    Kind() {}\n    Kind(int n) : nValue(n) {}\n',1)
        out[v]=s
    return out
def rnd():
    return ({f for f in F if random.random()<.4},random.sample(F,8),random.randrange(2),random.randrange(2))
def mut(sp):
    ini,o,k,i=set(sp[0]),list(sp[1]),sp[2],sp[3]
    for _ in range(random.choice([1,1,2])):
        r=random.random()
        if r<.5: x=o.pop(random.randrange(8)); o.insert(random.randrange(8),x)
        elif r<.9: ini^={random.choice(F)}
        elif r<.95: k^=1
        else: i^=1
    return ini,o,k,i
t=time.time()
def ev(sp):
    if time.time()-t>T: return
    s=build(sp); r=[]
    for v in TG:
        q=show(v,s[v],[]).split('\n'); r.append(sum(l[:2] in(' -',' +') for l in q) if q[0] else 999)
    return sum(r),r,sp
if __name__=='__main__':
    random.seed(seed); pop=[]; seen=set(); st=[({'VT','v','t','c','i','n','cat'},F,0,0),(set(),F,0,0)]
    with ThreadPoolExecutor(4) as ex:
        while time.time()-t<T:
            b=[]
            while len(b)<12:
                s=st.pop() if st else mut(random.choice(pop[:8])[2]) if pop and random.random()<.8 else rnd()
                k=repr((sorted(s[0]),[x for x in s[1] if x not in s[0]],s[2],s[3]))
                if k in seen: continue
                seen.add(k)
                if os.environ.get('KI') and 'K' not in s[0]: continue
                b.append(s)
            pop+=[x for x in ex.map(ev,b) if x]; pop.sort(key=lambda x:x[0]); pop=pop[:30]
    print(len(seen))
    for x in pop[:7]: print(x[0],x[1],'ini',''.join(sorted(x[2][0])),' '.join(f for f in x[2][1] if f not in x[2][0]),x[2][2:])
    for v in TG: open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%s/fi.cpp'%v,'w').write(build(pop[0][2])[v])
