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
struct Point_1406B0970
{
    int nX; // 0x00
    int nY; // 0x04

    Point_1406B0970(int nNewX, int nNewY)
        : nX(nNewX), nY(nNewY)
    {
    }
};

struct Rect_1406B0970
{
    int nLeft;   // 0x00
    int nTop;    // 0x04
    int nWidth;  // 0x08
    int nHeight; // 0x0C
};

class Layout_1406B0970
{
  public:
    char pad000[0xE0];      // 0x000
    int nOrientation;       // 0x0E0
    char pad0E4[0x104];     // 0x0E4
    Rect_1406B0970* pRects; // 0x1E8

    Point_1406B0970 sub_00000001406B0970(int nIndex);
};

// Returns the point just past the previous rectangle along the layout direction.
// 0x00000001406B0970
Point_1406B0970 Layout_1406B0970::sub_00000001406B0970(int nIndex)
{
    const Rect_1406B0970* pNext = pRects + nIndex;
    const Rect_1406B0970& tRect = pNext[-1];
    return nOrientation == 2 ? Point_1406B0970(tRect.nLeft, Get_L(tRect.nHeight) + tRect.nTop) : Point_1406B0970(tRect.nWidth + tRect.nLeft, tRect.nTop);
}
