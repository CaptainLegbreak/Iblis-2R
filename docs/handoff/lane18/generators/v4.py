from atom import w,W
for v in ('1408531A0','140852DD0','14068EDA0'):
    T='Element_'+v
    s=open(f'{W}{v}/a0.cpp').read()
    a=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T))
    A=f"std::allocator<{T}>"
    C=f"template<> template<> __forceinline void std::_Normal_allocator_traits<{A}>::construct<{T}, {T}>({A}& tAllocator, {T}* const pWhere, {T}&& tValue) {{ ::new (static_cast<void*>(pWhere)) {T}(EXPR); }}\n"
    for n,e in enumerate((f"static_cast<{T}&&>(tValue)",f"std::forward<{T}>(tValue)")): w(v,f'd{n}',s[:a]+C.replace("EXPR",e)+s[a:])
