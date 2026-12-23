from atom import w,W
v='1408C46A0'; T='Element_'+v
s=open(f'{W}{v}/e1.cpp').read()
a=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T)); b=s.index("\n",a)
H=s[a:s.index(" {",a)]
N="::new (static_cast<void*>(P)) T(static_cast<T&&>(*F))"
V=["for (; pFirst != pLast; ++pFirst, ++pTo)\n        "+N.replace("P)","pTo)").replace("*F","*pFirst")+";\n    return pTo;",
"for (; pFirst != pLast; ++pTo, ++pFirst)\n        sub_00000001408B7500(pTo, pFirst);\n    return pTo;",
"for (; pFirst != pLast; ++pFirst, ++pTo)\n        sub_00000001408B7500(pTo, pFirst);\n    return pTo;",
"const size_t nCount = pLast - pFirst;\n    for (size_t i = 0; i < nCount; ++i)\n        sub_00000001408B7500(pTo + i, pFirst + i);\n    return pTo + nCount;",
"const ptrdiff_t nDelta = pTo - pFirst;\n    for (; pFirst != pLast; ++pFirst)\n        sub_00000001408B7500(pFirst + nDelta, pFirst);\n    return pFirst + nDelta;",
"const ptrdiff_t nDelta = reinterpret_cast<char*>(pTo) - reinterpret_cast<char*>(pFirst);\n    for (; pFirst != pLast; ++pFirst)\n        sub_00000001408B7500(reinterpret_cast<T*>(reinterpret_cast<char*>(pFirst) + nDelta), pFirst);\n    return pTo;",
"while (pFirst != pLast)\n    {\n        T* const pFrom = pFirst;\n        T* const pNew = pTo;\n        ++pTo;\n        ++pFirst;\n        sub_00000001408B7500(pNew, pFrom);\n    }\n    return pTo;",
"for (T* pFrom = pFirst; pFrom != pLast; ++pFrom)\n    {\n        sub_00000001408B7500(pTo, pFrom);\n        ++pTo;\n    }\n    return pTo;",
"for (T* pFrom = pFirst; pFrom != pLast; ++pFrom)\n        sub_00000001408B7500(pTo++, pFrom);\n    return pTo;"]
for n,x in enumerate(V): 
    x=x.replace("(T*)",f"({T}*)").replace("<T*>",f"<{T}*>").replace("<T&&>",f"<{T}&&>").replace(") T(",f") {T}(").replace("T* const",T+"* const").replace("(T* ",f"({T}* ")
    w(v,f'g{n}',s[:a]+H+"\n{\n    "+x+"\n}"+s[b:])
