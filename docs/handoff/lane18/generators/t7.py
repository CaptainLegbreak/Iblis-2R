from atom import w,W
v='140C39440'
def rep(s,a,b):
    assert a in s,a
    return s.replace(a,b)
s=open(f'{W}{v}/e0.cpp').read()
N="inline void* operator new(unsigned long long nSize, int nAlignment) noexcept"
L=[rep(s,N,"__declspec(restrict) "+N),rep(s,N,"__declspec(allocator) "+N),rep(s,N,"__declspec(allocator) __declspec(restrict) "+N),
 rep(s,N,"namespace std { enum class align_val_t : unsigned long long {}; struct nothrow_t {}; }\nextern const std::nothrow_t tNoThrow;\ninline void* operator new(unsigned long long nSize, std::align_val_t nAlignment, const std::nothrow_t&) noexcept").replace("Alloc(nSize, nAlignment)","Alloc(nSize, (unsigned long long)nAlignment)").replace("new (16) ","new (std::align_val_t(16), std::nothrow_t()) ")]
for n,t in enumerate(L): w(v,f'g{n}',t)
