from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1406FED90'; T='Value_'+v
s=open(f'{W}{v}/a0.cpp').read()
R=s[s.index("struct Shared_140647EB0;"):s.index("struct Pair_140647EB0")]
R2='''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140647EB0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                // 0x0C
};
struct Ref_140647EB0
{
    Shared_140647EB0* pShared;

    Ref_140647EB0(Ref_140647EB0&& other) : pShared(other.pShared) { other.pShared = nullptr; }
    Ref_140647EB0(const Ref_140647EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};
'''
C=f"    {T}(const {T}& other);   // 0x0000000140647EB0\n"; assert C in s
s=rep(s,R,R2)
s=rep(s,C,f"    {T}(const {T}& other);\n")
i=s.index(f"{T}* sub_00000001406FF0D0")
s=s[:i]+f'''// The copy constructor verified for 0x0000000140647EB0, here because the caller was compiled knowing which registers it
// leaves alone.
// 0x0000000140647EB0
__declspec(noinline) {T}::{T}(const {T}& other) = default;
'''+s[i:]
w(v,'b0',s)
s2=rep(s,f"    {T}({T}&& other) = default;",f"    {T}({T}&& other) = default;\n    struct Copy {{}};\n    {T}() {{}}")
i=s.index("// The copy constructor verified"); j=s.index(f"{T}* sub_00000001406FF0D0")
s3=s[:i]+f'''// The body verified for 0x0000000140647EB0, here because the caller was compiled knowing which registers it leaves alone.
// 0x0000000140647EB0
static __declspec(noinline) {T}* sub_0000000140647EB0({T}* pThis, const {T}& other)
{{
    return new (pThis) {T}(other);
}}
'''+s[j:]
s3=rep(s3,f"    {T}(const {T}& other);\n",f"    {T}(const {T}& other) = default;\n")
A=f"std::allocator<{T}>"
k=s3.index(f"template<> __forceinline {T}* std::vector<{T}>::_Umove(")
s3=s3[:k]+f"template<> template<> __forceinline void std::_Normal_allocator_traits<{A}>::construct<{T}, {T}&>({A}& tAllocator, {T}* const pWhere, {T}& tValue) {{ sub_0000000140647EB0(pWhere, tValue); }}\n"+s3[k:]
w(v,'b1',s3)
