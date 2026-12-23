from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1406FED90'; T='Value_'+v
s=open(f'{W}{v}/b1.cpp').read()
P1="    void* p10;                                  // 0x10\n    void* p18;                                  // 0x18\n"; assert P1 in s
PV=[P1,"    struct Text { const char* pData; unsigned long long nSize; } t10;   // 0x10\n","    unsigned long long n10;                     // 0x10\n    unsigned long long n18;                     // 0x18\n","    struct Text { const char* pData; unsigned long long nSize; Text(const Text& t) : pData(t.pData), nSize(t.nSize) {} Text() {} } t10;   // 0x10\n","    void* a10[2];                               // 0x10\n"]
A=f"std::allocator<{T}>"
k=f"template<> __forceinline {T}* std::vector<{T}>::_Umove("
CX=["",f"template<> template<> __forceinline void std::_Normal_allocator_traits<{A}>::construct<{T}, {T}>({A}& tAllocator, {T}* const pWhere, {T}&& tValue) {{ ::new (static_cast<void*>(pWhere)) {T}(static_cast<{T}&&>(tValue)); }}\n"]
UM=s[s.index(k):s.index("\n",s.index(k))]
UV=[UM]
CN=f"template<> __forceinline void std::vector<{T}>::_Umove_if_noexcept("
i=s.index(CN); UN=s[i:s.index("\n",i)]
UNV=[UN,CN+f"{T}* pFirst, {T}* pLast, {T}* pTo)\n{{\n    for (; pFirst != pLast; ++pTo, ++pFirst)\n        sub_0000000140647EB0(pTo, *pFirst);\n}}",CN+f"{T}* pFirst, {T}* pLast, {T}* pTo)\n{{\n    std::_Uninitialized_backout_al<{A}> tBackout{{pTo, _Getal()}};\n    for (; pFirst != pLast; ++pFirst)\n        tBackout._Emplace_back(*pFirst);\n    tBackout._Release();\n}}"]
n=0
for p,c,u in itertools.product(PV,CX,UNV):
    t=rep(rep(s,P1,p),UN,u); t=t.replace(k,c+k,1); w(v,f'c{n:02d}',t); n+=1
