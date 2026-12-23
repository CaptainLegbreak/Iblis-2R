from atom import w,W
import itertools
v='140C39440'
s=open(f'{W}{v}/a1.cpp').read()
def rep(s,a,b):
    assert a in s,a
    return s.replace(a,b)
s=rep(s,f"new (16) Maps_{v}()",f"new (16) Maps_{v}")
M="nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}"
s=rep(s,": "+M,"{ nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }")
X="InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); nCount = 0; }"
assert X in s
MU=[s,s.replace(f"Mutex_{v}() {{ "+X,f"Mutex_{v}() : nCount(0) {{ InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); }}"),
 s.replace("    char aSection[0x28];                    // 0x00","    struct Section { char a[0x28]; Section() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)a); } } aSection;").replace(f"Mutex_{v}() {{ "+X,f"Mutex_{v}() : nCount(0) {{}}")]
B0=f"pResult->p = new (16) Object_{v}(pOwner);"
BO=[B0,f"void* pMemory = GetAllocator()->Alloc(sizeof(Object_{v}), 16);\n    if (pMemory)\n        pResult->p = new (pMemory) Object_{v}(pOwner);\n    else\n        pResult->p = nullptr;",
f"Object_{v}* pObject = new (16) Object_{v}(pOwner);\n    pResult->p = pObject;"]
PL="inline void* operator new(unsigned long long, void* p) noexcept { return p; }\n"
for (i,m),(j,b) in itertools.product(enumerate(MU),enumerate(BO)):
    t=rep(m,B0,b)
    if j==1: t=t.replace("inline void* operator new(",PL+"inline void* operator new(",1)
    w(v,f'b{i}{j}',t)
