from atom import w,W
import itertools
v='140C39250'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(f'{W}{v}/a23.cpp').read()
C=": p08(nullptr), n10(0), a14() {}"
CV=[": p08(nullptr), a14() { memset(&n10, 0, sizeof(n10)); }",": p08(nullptr) { a14[0] = 0; a14[1] = 0; memset(&n10, 0, sizeof(n10)); }",": p08(nullptr) { memset(a14, 0, sizeof(a14)); memset(&n10, 0, sizeof(n10)); }",": p08(nullptr) { memset(&n10, 0, sizeof(n10)); memset(a14, 0, sizeof(a14)); }"]
V0="Vector_1410F4210 tLast;                 // 0x440"
VV=[V0,"void* p440 = nullptr;                   // 0x440\n    void* p448 = nullptr;                   // 0x448\n    void* p450 = nullptr;                   // 0x450"]
B0=f"pResult->p = new (16) Object_{v}(pOwner);\n    return pResult;"
X0=B0
q=s.index("void* pMemory = Get"); B0=s[q:s.index("return pResult;",q)+15]
BV=[B0,X0,f"new (pResult) Holder_{v}(new (16) Object_{v}(pOwner));\n    return pResult;",
f"void* pMemory = GetAllocator()->Alloc(sizeof(Object_{v}), 16);\n    if (pMemory)\n    {{\n        pResult->p = new (pMemory) Object_{v}(pOwner);\n        return pResult;\n    }}\n    pResult->p = nullptr;\n    return pResult;"]
PL="inline void* operator new(unsigned long long, void* p) noexcept { return p; }\n"
for (i,c),(j,x),(k,b) in itertools.product(enumerate(CV),enumerate(VV),enumerate(BV)):
    t=rep(rep(rep(s,C,c),V0,x),B0,b)
    if 0: t=t.replace("inline void* operator new(",PL+"inline void* operator new(",1)
    w(v,f'b{i}{j}{k}',t)
