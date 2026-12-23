from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1406FED90'; T='Value_'+v
s=open(f'{W}{v}/c18.cpp').read()
D=f"{T}* sub_00000001406FF0D0(void* pUnused, {T}* pFirst, {T}* pLast, {T}* pDest);   // 0x00000001406FF0D0\n"
B=[f"    for (; pFirst != pLast; ++pDest, ++pFirst)\n        new (pDest) {T}(static_cast<{T}&&>(*pFirst));\n    return pDest;\n",f"    for (; pFirst != pLast; ++pFirst, ++pDest)\n        new (pDest) {T}(static_cast<{T}&&>(*pFirst));\n    return pDest;\n",f"    while (pFirst != pLast)\n    {{\n        new (pDest) {T}(static_cast<{T}&&>(*pFirst));\n        ++pFirst;\n        ++pDest;\n    }}\n    return pDest;\n"]
n=0
for b in B:
    x=f"// Moves a range of the values into raw memory.\n// 0x00000001406FF0D0\nSTATIC{T}* sub_00000001406FF0D0(void* pUnused, {T}* pFirst, {T}* pLast, {T}* pDest)\n{{\n{b}}}\n"
    w(v,f'e{n}',rep(s,D,x.replace("STATIC","static __declspec(noinline) ")))
    # own target
    i=s.index("extern \"C\" long _Interlocked"); j=s.index("// The body verified")
    w('1406FF0D0',f'a{n}',"#include <new>\n\n"+(s[i:j]+x.replace("STATIC","")).replace(v,"1406FF0D0"))
    n+=1
