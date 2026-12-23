from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1406FED90'; T='Value_'+v
s=open(f'{W}{v}/c18.cpp').read()
k=f"template<> __forceinline {T}* std::vector<{T}>::_Umove("; i=s.index(k); UM=s[i:s.index("\n",i)]; print(UM)
H=UM[:UM.index("{")]
F="sub_00000001406FF0D0"
UV=[UM,H+f"{{ {T}* p = pFirst; return {F}(nullptr, p, pLast, pTo); }}",H+f"{{ {T}* p = pTo; return {F}(nullptr, pFirst, pLast, p); }}",H+f"{{ {T}* p = pLast; {T}* const pT = pTo; {T}* const pF = pFirst; return {F}(nullptr, pF, p, pT); }}",H+f"{{ {F}(nullptr, pFirst, pLast, pTo); return pTo; }}",H+f"{{ if (!pTo) __assume(0); return {F}(nullptr, pFirst, pLast, pTo); }}"]
k=f"template<> __forceinline void std::vector<{T}>::_Change_array("; i=s.index(k); CA=s[i:s.index("\n",i)]
H=CA[:CA.index("{")]
CV=[CA,H+"{ long long nP = (long long)pNew; const long long nS = (long long)nSize; sub_00000001406F6270((long long*)this, nP, nS, (long long)nCapacity); }",H+"{ long long* pV = (long long*)this; sub_00000001406F6270(pV, reinterpret_cast<long long>(pNew), nSize, nCapacity); }"]
IN=f"template<> __forceinline void std::vector<{T}>::_Umove_if_noexcept("; i=s.index(IN); UN=s[i:s.index("\n",i)]
H=UN[:UN.index("{")]
NV=[UN,H+f"\n{{\n    {T}* p = pTo;\n    for (; pFirst != pLast; ++p, ++pFirst)\n        sub_0000000140647EB0(p, *pFirst);\n}}",H+f"\n{{\n    for ({T}* pFrom = pFirst; pFrom != pLast; ++pFrom)\n        sub_0000000140647EB0(pTo++, *pFrom);\n}}"]
n=0
for u,c,m in itertools.product(UV,CV,NV): w(v,f'd{n:02d}',rep(rep(rep(s,UM,u),CA,c),UN,m)); n+=1
