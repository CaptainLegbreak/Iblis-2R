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
// Makes a 32-bit image block of the given size and converts the source block's pixels into it; returns a reference
// to the new block (null when the allocation fails).
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;                                               // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern const char g_0000000141756F50[]; // 0x0000000141756F50
struct Block_1410C0580
{
    const void* pVtbl;    // 0x00
    volatile long nUses;  // 0x08
    volatile long nWeaks; // 0x0C
    char* pPayload;       // 0x10
    unsigned int nSize;   // 0x18
};
struct Ref_1410C0580
{
    Block_1410C0580* pBlock;
};
struct Extent_1410C3C80
{
    int nWidth;  // 0x00
    int nHeight; // 0x04
    int nDepth;  // 0x08
};

void sub_000000014107D3D0(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount); // 0x000000014107D3D0

// Makes a block of four bytes per element of the extent and converts the source block's elements into it (a null
// reference when the allocation fails).
// 0x00000001410C3C80
Ref_1410C0580* sub_00000001410C3C80(Ref_1410C0580* pResult, const Ref_1410C0580* pSource, const Extent_1410C3C80* pExtent)
{
    int nArea = pExtent->nDepth * pExtent->nHeight;
    int nWidth = Get_L(pExtent->nWidth);
    int nCount = nWidth * nArea;
    unsigned int nSize = nCount * 4;
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->nSize = nSize;
    pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    _InterlockedIncrement(&pBlock->nUses);
    sub_000000014107D3D0(pSource->pBlock->pPayload, nullptr, pBlock->pPayload, nullptr, nCount);
    pResult->pBlock = pBlock;
    return pResult;
}
