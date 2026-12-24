from atom import w,W
v='1404EDE50'; s=open(f'{W}{v}/a0.cpp').read()
i=s.index("template decltype(auto)"); H=s[:i]; N="Element_14054CCB0"; P=f"Pair_{v}"
f=f'''// 0x00000001404EDE50
{N}& sub_00000001404EDE50(entt::registry& tRegistry, entt::entity nEntity, ARGS)
{{
    return tRegistry.emplace_or_replace<{N}>(nEntity, EXPR);
}}
'''
for n,(a,e) in enumerate(((f"const {P}& tFirst, const {P}& tSecond","tFirst, tSecond"),(f"{P} tFirst, {P} tSecond","tFirst, tSecond"),(f"{P} tFirst, {P} tSecond","std::move(tFirst), std::move(tSecond)"),(f"const {P}& tFirst, const {P}& tSecond",f"{P}(tFirst), {P}(tSecond)"))):
    w(v,f'c{n}',H+f.replace("ARGS",a).replace("EXPR",e))
