#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
#include <atomic>
#include <intrin.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Body_140806BE0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs; // 0x08
    int nUnknown0C;      // 0x0C
    int nCapacity;       // 0x10: negative when the characters live on the heap
    char aUnknown14[0x20 - 0x14];
    char aInline[8]; // 0x20: the characters, or the heap pointer to them

    const char* Chars()
    {
        const char* sz = aInline;
        if (nCapacity < 0)
            sz = *(const char* const*)sz;
        return sz;
    }
};
// A counted string.
struct Ref_140806BE0
{
    Body_140806BE0* pBody;

    Ref_140806BE0(const Ref_140806BE0& tOther)
        : pBody(Get_L(tOther.pBody))
    {
        if (pBody)
            ++*(std::atomic<int>*)(&pBody->nRefs);
    }
    ~Ref_140806BE0()
    {
        Body_140806BE0* pLast = pBody;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs))--) == 1)
        {
            pLast->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pLast, 0);
            else
                sub_00000001407E3030(pLast, 0);
        }
    }
    const char* Chars() const
    {
        return pBody ? pBody->Chars() : nullptr;
    }
    char* Unshare();
};
struct Ref;
void sub_00000001407E4FE0(Ref* pString);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);         // 0x00000001407F01C0
struct String_1407E4C80;
void sub_00000001407E4C80(String_1407E4C80** pString);   // 0x00000001407E4C80

// The characters to write to, once no one else shares them.
inline char* Ref_140806BE0::Unshare()
{
    if (!(pBody > nullptr))
        return nullptr;
    sub_00000001407E4FE0((Ref*)this);
    return (char*)pBody->Chars();
}
inline void Normalize_140806BE0(Ref_140806BE0& tName)
{
    const char* sz = tName.Chars();
    if (sz > 0 && *sz)
    {
        sub_00000001407F01C0(tName.Unshare());
        sub_00000001407E4C80((String_1407E4C80**)&tName);
    }
}

struct TextView_140806BE0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
inline unsigned int Length_140806BE0(const Ref_140806BE0& tName)
{
    return tName.pBody ? tName.pBody->nCapacity & 0x3FFFFFFF : 0;
}

struct Result_140806BE0
{
    void* p;
};
struct Lookup_140806BE0;
struct LookupVtbl_140806BE0
{
    void* aSlots[6];
    Result_140806BE0* (*pfnFind)(Lookup_140806BE0* pThis, Result_140806BE0* pResult, TextView_140806BE0* pName, bool bFlag, void* pContext); // 0x30
};
struct Lookup_140806BE0
{
    const LookupVtbl_140806BE0* pVtbl;
};

// Finds by name: brings a copy of the name into its settled form, then asks the table (slot 6) with its characters.
// 0x0000000140806BE0
Result_140806BE0* sub_0000000140806BE0(Lookup_140806BE0* pLookup, Result_140806BE0* pResult, const Ref_140806BE0& tWanted, bool bFlag, void* pContext)
{
    Ref_140806BE0 tName(tWanted);
    Normalize_140806BE0(tName);
    TextView_140806BE0 tView;
    tView.pText = tName.Chars();
    tView.nLength = Length_140806BE0(tName);
    pLookup->pVtbl->pfnFind(pLookup, pResult, &tView, bFlag, pContext);
    return pResult;
}
