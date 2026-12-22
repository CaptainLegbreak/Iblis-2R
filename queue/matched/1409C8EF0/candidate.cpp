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
// Move-constructs [pFirst, pLast) into raw storage at pDest (0x58-byte elements: a pointer and a three-pointer
// buffer taken over, three ints copied, and a callback slot moved by 0x14008F8C0); returns the end of the
// destination.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Element_00000001409C8EF0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    unsigned long long aCallback[5];        // 0x30
};

// 0x00000001409C8EF0
Element_00000001409C8EF0* sub_00000001409C8EF0(Element_00000001409C8EF0* pFirst, Element_00000001409C8EF0* pLast, Element_00000001409C8EF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->p00 = pFirst->p00;
        pFirst->p00 = 0;
        pDest->p08 = pFirst->p08;
        pDest->p10 = pFirst->p10;
        pFirst->p08 = 0;
        pFirst->p10 = 0;
        pDest->p18 = pFirst->p18;
        // non-original: a use of the source pointer that leaves no code.
        {
            void* pNull;
            if (pFirst->p08) pNull = 0; else pNull = (void*)(pFirst->p08);
            if (pNull) { _ReadWriteBarrier(); }
        }
        Put_L(pFirst->p18, 0);
        Put_L(pDest->n20, pFirst->n20);
        pDest->n24 = pFirst->n24;
        pDest->n28 = pFirst->n28;
        pDest->aCallback[0] = 1;
        sub_000000014008F8C0(pDest->aCallback, pFirst->aCallback);
    }
    return pDest;
}
