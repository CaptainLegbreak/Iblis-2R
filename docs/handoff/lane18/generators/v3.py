from atom import w,W
v='1408C46A0'; T='Element_'+v
s=open(f'{W}{v}/a0.cpp').read()
a=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T)); b=s.index("\n",a)
H=s[a:s.index(" {",a)]
BO="    std::_Uninitialized_backout_al<std::allocator<T>> tBackout{PT, tAl};\n    for (; F != L; ++F)\n        tBackout._Emplace_back(static_cast<T&&>(*F));\n    return tBackout._Release();\n"
def h(sig,pre,F,L,PT): return f"__forceinline T* MoveRange({sig}, std::allocator<T>& tAl)\n{{\n{pre}"+BO.replace("PT",PT).replace("++F",f"++{F}").replace("(; F",f"(; {F}").replace("!= L",f"!= {L}").replace("*F",f"*{F}")+"}\n"
V=[h("T* const& rF, T* const& rL, T* const& rT","    T* pF = rF;\n    T* const pL = rL;\n    T* const pT = rT;\n","pF","pL","pT"),
h("T* pF, T* const& rL, T* pT","","pF","rL","pT"),
h("T* pF, T* const pL, T* const& pT","","pF","pL","pT"),
h("T* const& rF, T* pL, T* pT","    T* pF = rF;\n","pF","pL","pT"),
h("T* pT, T* pL, T* pF","","pF","pL","pT"),
]
n=0
for x in V:
    args="pTo, pLast, pFirst" if x is V[4] else "pFirst, pLast, pTo"
    t=s[:a]+x+H+"\n{\n    return MoveRange("+args+", _Getal());\n}"+s[b:]
    w(v,f'c{n}',t.replace("<T>",f"<{T}>").replace("T*",T+"*").replace("T&&",T+"&&")); n+=1
# direct: element reference named, placement helper
V=["    for (; pFirst != pLast; ++pFirst, ++pTo)\n    {\n        T& tFrom = *pFirst;\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(tFrom));\n    }\n    return pTo;\n",
"    for (; pFirst != pLast; ++pTo, ++pFirst)\n    {\n        T& tFrom = *pFirst;\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(tFrom));\n    }\n    return pTo;\n",
"    for (T* pFrom = pFirst; pFrom != pLast; ++pFrom)\n    {\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(*pFrom));\n        ++pTo;\n    }\n    return pTo;\n",
"    auto tFirst = std::make_move_iterator(pFirst);\n    const auto tLast = std::make_move_iterator(pLast);\n    std::_Uninitialized_backout_al<std::allocator<T>> tBackout{pTo, _Getal()};\n    for (; tFirst != tLast; ++tFirst)\n        tBackout._Emplace_back(*tFirst);\n    return tBackout._Release();\n",
"    std::_Uninitialized_backout_al<std::allocator<T>> tBackout{pTo, _Getal()};\n    while (pFirst != pLast)\n        tBackout._Emplace_back(static_cast<T&&>(*pFirst++));\n    return tBackout._Release();\n",
"    std::_Uninitialized_backout_al<std::allocator<T>> tBackout{pTo, _Getal()};\n    for (; pFirst != pLast; ++pFirst)\n    {\n        T& tFrom = *pFirst;\n        tBackout._Emplace_back(static_cast<T&&>(tFrom));\n    }\n    return tBackout._Release();\n"]
for x in V:
    w(v,f'c{n}',s[:a]+H+"\n{\n"+x.replace("<T>",f"<{T}>").replace("T&&",T+"&&").replace(") T(",f") {T}(").replace("T& ",T+"& ").replace("(T* ",f"({T}* ")+"}"+s[b:]); n+=1
