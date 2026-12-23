from atom import w,W
v='1408C46A0'; T='Element_'+v
s=open(f'{W}{v}/e1.cpp').read()
a=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T)); b=s.index("\n",a)
H=s[a:s.index(" {",a)]
P=['''__forceinline void MoveTo(T& tFrom, T* pTo) { ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(tFrom)); }
''','''__forceinline void MoveTo(T& tFrom, T* const& pTo) { ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(tFrom)); }
''','''__forceinline void MoveTo(T* const& pFrom, T* const& pTo) { T* const pT = pTo; T* const pF = pFrom; ::new (static_cast<void*>(pT)) T(static_cast<T&&>(*pF)); }
''','''struct Range { T* pTo; T* pFrom; };
''','''struct Range { T* pFrom; T* pTo; };
''','''struct Out { T* pLast; __forceinline void Add(T& tFrom) { ::new (static_cast<void*>(pLast)) T(static_cast<T&&>(tFrom)); ++pLast; } };
''','''struct Out { T* pFirst; T* pLast; __forceinline void Add(T* pFrom) { T* const p = pLast; pLast = p + 1; ::new (static_cast<void*>(p)) T(static_cast<T&&>(*pFrom)); } };
''']
L="for (; pFirst != pLast; ++pTo, ++pFirst)\n        "
B=[L+"MoveTo(*pFirst, pTo);\n    return pTo;",L+"MoveTo(*pFirst, pTo);\n    return pTo;",L+"MoveTo(pFirst, pTo);\n    return pTo;",
"Range r = { pTo, pFirst };\n    for (; r.pFrom != pLast; ++r.pTo, ++r.pFrom)\n        ::new (static_cast<void*>(r.pTo)) T(static_cast<T&&>(*r.pFrom));\n    return r.pTo;",
"Range r = { pFirst, pTo };\n    for (; r.pFrom != pLast; ++r.pTo, ++r.pFrom)\n        ::new (static_cast<void*>(r.pTo)) T(static_cast<T&&>(*r.pFrom));\n    return r.pTo;",
"Out tOut = { pTo };\n    for (; pFirst != pLast; ++pFirst)\n        tOut.Add(*pFirst);\n    return tOut.pLast;","Out tOut = { pTo, pTo };\n    for (; pFirst != pLast; ++pFirst)\n        tOut.Add(pFirst);\n    return tOut.pLast;"]
B+=["const size_t nBytes = reinterpret_cast<char*>(pLast) - reinterpret_cast<char*>(pFirst);\n    for (T* pFrom = pFirst; pFrom != pLast; pFrom = pFrom + 1)\n    {\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(*pFrom));\n        pTo = pTo + 1;\n    }\n    return pTo;",
"T* pFrom = pFirst;\n    T* p = pTo;\n    for (; pFrom != pLast; ++p, ++pFrom)\n        ::new (static_cast<void*>(p)) T(static_cast<T&&>(*pFrom));\n    return p;"]
P+=["",""]
def t(x): 
    import re
    return re.sub(r"\bT\b",T,x)
for n,(p,x) in enumerate(zip(P,B)): w(v,f'h{n}',s[:a]+t(p)+H+"\n{\n    "+t(x)+"\n}"+s[b:])
