from atom import w,W
Q='/home/claude/iblis-2r/queue/matched/'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(Q+'1404F2480/candidate.cpp').read()
v='1404EDE50'
i=s.index("// Inlined at both calls"); j=s.index("template<> template<> entt::storage_traits")
N="Element_14054CCB0"
s=s[:i]+f'''template<> template<> {N}* std::vector<{N}>::_Emplace_reallocate<{N}>({N}* const pWhere, {N}&& tValue);   // 0x0000000140548110
// iblis: differs the linker folded the version for a value into the one for a const reference

'''+s[j:]
i=s.index("struct Element_140547080"); j=s.index("};\n",i)+3
s=s[:i]+f'''struct alignas(16) Vector4_{v}
{{
    float x;
    float y;
    float z;
    float w;
}};
struct Pair_{v}
{{
    Vector4_{v} a;
    Vector4_{v} b;
}};
// A box that holds nothing yet.
struct Box_{v}
{{
    Vector4_{v} tMin = {{ 3.40282347e+38f, 3.40282347e+38f, 3.40282347e+38f, 1.0f }};
    Vector4_{v} tMax = {{ -3.40282347e+38f, -3.40282347e+38f, -3.40282347e+38f, 1.0f }};
}};
struct {N}
{{
    Pair_{v} tFirst;                        // 0x00
    Pair_{v} tSecond;                       // 0x20
    Box_{v} tBox;                           // 0x40
}};
'''+s[j:]
s=s.replace("Element_140547080",N).replace("0000000140524590","000000014051F3D0").replace("00000001404F2480","00000001404EDE50")
s=rep(s,"gives an entity a component with its default values, or puts them back when it has one.","gives an entity a component made from two values and an empty box, or sets them when it has one.")
E1=f"emplace_or_replace<{N}>(const entt::entity nEntity);"
w(v,'a0',rep(s,E1,f"emplace_or_replace<{N}, const Pair_{v}&, const Pair_{v}&>(const entt::entity nEntity, const Pair_{v}& tFirst, const Pair_{v}& tSecond);"))
w(v,'a1',rep(s,E1,f"emplace_or_replace<{N}, Pair_{v}&, Pair_{v}&>(const entt::entity nEntity, Pair_{v}& tFirst, Pair_{v}& tSecond);"))
# 14068F160
s=open(Q+'140557E30/candidate.cpp').read(); e=open(Q+'1405D8500/candidate.cpp').read()
v='14068F160'; T='Value_'+v
el=e[e.index("struct Pair_1405D8500"):e.index("// Copy constructor")].replace("Record_1405D8500",T)
el=rep(el,"Ref_1405D8500 tRef; ","Ref_1405D8500 tRef; ").replace(f"    {T}(const {T}& other);",f"    {T}(const {T}& other);   // 0x00000001405D8500\n    {T}({T}&& other) = default;")
ref='''struct Shared_1405D8500;
struct Ref_1405D8500
{
    Shared_1405D8500* pShared;

    Ref_1405D8500(Ref_1405D8500&& other) : pShared(other.pShared) { other.pShared = nullptr; }
    Ref_1405D8500(const Ref_1405D8500& other);
};
'''
i=s.index("struct Value_140557E30"); j=s.index("// The standard allocator with")
s2=s[:i]+ref+el+f'''{T}* sub_000000014068F4A0(void* pUnused, {T}* pFirst, {T}* pLast, {T}* pDest);   // 0x000000014068F4A0
void sub_0000000140686640(long long* pObject, long long nNew, long long nSize, long long nCapacity);   // 0x0000000140686640

'''+s[j:]
import re
ls=[l for l in s2.split("\n") if "construct<" not in l]
s2="\n".join(ls).replace("Value_140557E30",T).replace("sub_00000001405621B0","sub_000000014068F4A0")
i=s2.index("{ sub_0000000140562110("); j=s2.index("\n",i)
s2=s2[:i]+"{ sub_0000000140686640((long long*)this, (long long)pNew, (long long)nSize, (long long)nCapacity); }"+s2[j:]
s2=s2.replace("0x0000000140557E30","0x000000014068F160").replace(f"_Emplace_reallocate<const {T}&>",f"_Emplace_reallocate<{T}>").replace(f"pWhere, const {T}& tValue",f"pWhere, {T}&& tValue")
w(v,'a0',s2)
