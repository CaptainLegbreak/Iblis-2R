from atom import w,W
v='14055C7A0'; s=open(f'{W}{v}/a0.cpp').read()
i=s.index("template decltype(auto)"); H=s[:i]; N="Element_1405BB780"; P=f"Pair_{v}"
f=f'''// 0x000000014055C7A0
{N}& sub_000000014055C7A0(entt::registry& tRegistry, entt::entity nEntity, ARGS)
{{
    return tRegistry.emplace_or_replace<{N}>(nEntity, EXPR);
}}
'''
for n,(a,e) in enumerate(((f"const {P}& tFirst, const {P}& tSecond","tFirst, tSecond"),(f"{P} tFirst, {P} tSecond","tFirst, tSecond"),(f"{P} tFirst, {P} tSecond","std::move(tFirst), std::move(tSecond)"),(f"const {P}& tFirst, const {P}& tSecond",f"{P}(tFirst), {P}(tSecond)"))):
    w(v,f'c{n}',H+f.replace("ARGS",a).replace("EXPR",e))
