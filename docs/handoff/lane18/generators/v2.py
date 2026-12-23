from atom import w,W
v='1408C46A0'; T='Element_'+v
s=open(f'{W}{v}/a0.cpp').read()
a=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T)); b=s.index("\n",a)
H=s[a:s.index(" {",a)]
V=["for (; pFirst != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(*pFirst));\n    return pTo;",
"for (; pFirst != pLast; ++pTo, ++pFirst)\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(*pFirst));\n    return pTo;",
"while (pFirst != pLast)\n        ::new (static_cast<void*>(pTo++)) T(static_cast<T&&>(*pFirst++));\n    return pTo;",
"while (pFirst != pLast)\n    {\n        ::new (static_cast<void*>(pTo)) T(static_cast<T&&>(*pFirst));\n        ++pFirst;\n        ++pTo;\n    }\n    return pTo;",
"const ptrdiff_t nDelta = pTo - pFirst;\n    for (; pFirst != pLast; ++pFirst)\n        ::new (static_cast<void*>(pFirst + nDelta)) T(static_cast<T&&>(*pFirst));\n    return pFirst + nDelta;",
"std::_Uninitialized_backout_al<std::allocator<T>> tBackout{pTo, _Getal()};\n    for (; pFirst != pLast; ++pFirst)\n        tBackout._Emplace_back(static_cast<T&&>(*pFirst));\n    return tBackout._Release();"]
for n,x in enumerate(V): w(v,f'b{n}',s[:a]+H+"\n{\n    "+x.replace("T&&",T+"&&").replace(") T(",f") {T}(").replace("<T>",f"<{T}>")+"\n}"+s[b:])
