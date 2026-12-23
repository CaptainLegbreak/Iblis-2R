from atom import w,W
v='14055C7A0'
for k in(0,1,2):
    s=open(f'{W}{v}/c{k}.cpp').read()
    i=s.index("// 0x000000014055C7A0")
    N="Element_1405BB780"; P=f"Pair_{v}"
    for m,(A,E) in enumerate((("tFirst, tSecond","tFirst, tSecond"),("tFirst, tSecond","std::forward<TA>(tFirst), std::forward<TB>(tSecond)"))):
        TA,TB=((f"const {P}&",)*2 if k==0 else (f"{P}&",)*2 if k==1 else (f"{P}",)*2)
        sp=f'''// EnTT's own function, inlined here.
template<> template<> __forceinline decltype(auto) entt::basic_registry<entt::entity>::emplace_or_replace<{N}, {TA}, {TB}>(const entt::entity nEntity, {TA}{"&&" if k==2 else ""} tFirst, {TB}{"&&" if k==2 else ""} tSecond)
{{
    auto* pPool = assure<{N}>();
    return pPool->contains(nEntity)
        ? pPool->patch(*this, nEntity, [&](auto& tValue) {{ tValue = {N}{{ {A} }}; }})
        : pPool->emplace(*this, nEntity, {E.replace("TA",TA).replace("TB",TB)});
}}

'''
        w(v,f'd{k}{m}',s[:i]+sp+s[i:])
