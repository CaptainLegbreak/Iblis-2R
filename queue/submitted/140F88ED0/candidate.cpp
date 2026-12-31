#include <emmintrin.h>
struct Pair_140F88ED0 { unsigned int x, y; };
template <class T> struct Stream_140F88ED0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    __forceinline T* Begin() const { return pData; }
    __forceinline T* End() const { return (T*)((char*)pData + (nStride ? nCount * nStride : (unsigned int)sizeof(T))); }
};
struct I
{
    __m128 m;
    __forceinline I() {}
    __forceinline I(const __m128 v) : m(v) {}
    __forceinline I(const unsigned int n) : m(_mm_castsi128_ps(_mm_set1_epi32((int)n))) {}
};
__forceinline I operator&(const I& a, const I& b) { return I(_mm_and_ps(a.m, b.m)); }
__forceinline I operator|(const I& a, const I& b) { return I(_mm_or_ps(a.m, b.m)); }
__forceinline I operator+(const I& a, const I& b) { return I(_mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a.m), _mm_castps_si128(b.m)))); }
template <int N> __forceinline I Left(const I& a) { return I(_mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(a.m), N))); }
template <int N> __forceinline unsigned int Left(const unsigned int a) { return a << N; }
__forceinline I& operator&=(I& a, const I& b) { a.m = _mm_and_ps(a.m, b.m); return a; }
__forceinline I& operator|=(I& a, const I& b) { a.m = _mm_or_ps(a.m, b.m); return a; }
struct Two { I x, y; };
__forceinline void Both(Two& v, const I m16, const I m8, const I m4, const I m2, const I m1)
{
    v.y &= m16; v.x &= m16;
    v.y |= Left<8>(v.y); v.x |= Left<8>(v.x); v.y &= m8; v.x &= m8;
    v.y |= Left<4>(v.y); v.x |= Left<4>(v.x); v.y &= m4; v.x &= m4;
    v.y |= Left<2>(v.y); v.x |= Left<2>(v.x); v.y &= m2; v.x &= m2;
    v.y |= Left<1>(v.y); v.x |= Left<1>(v.x); v.y &= m1; v.x &= m1;
}
template <class T> __forceinline T Spread(T v)
{
    v = v & T(0xFFFFu);
    v = (v | Left<8>(v)) & T(0x00FF00FFu);
    v = (v | Left<4>(v)) & T(0x0F0F0F0Fu);
    v = (v | Left<2>(v)) & T(0x33333333u);
    v = (v | Left<1>(v)) & T(0x55555555u);
    return v;
}
// Weaves the low sixteen bits of two numbers into one: the first takes the even bits, the second the odd ones.
// 0x0000000140F88ED0
void sub_0000000140F88ED0(const Stream_140F88ED0<unsigned int>* pOut, const Stream_140F88ED0<const Pair_140F88ED0>* pIn)
{
    unsigned int* p = pOut->Begin();
    unsigned int* const pEnd = pOut->End();
    const Pair_140F88ED0* q = pIn->Begin();
    for (; p <= pEnd - 4; p += 4, q += 4)
    {
        const I m16(0xFFFFu), m8(0x00FF00FFu), m4(0x0F0F0F0Fu), m2(0x33333333u), m1(0x55555555u);
        const __m128 a = _mm_load_ps((const float*)q), b = _mm_load_ps((const float*)(q + 2));
        Two t; t.x = _mm_shuffle_ps(a, b, 0x88); t.y = _mm_shuffle_ps(a, b, 0xDD); Both(t, m16, m8, m4, m2, m1);
        _mm_storeu_ps((float*)p, (t.x | (t.y + t.y)).m);
    }
    for (; p < pEnd; ++p, ++q)
    {
        *p = Spread(q->x) + Spread(q->y) * 2;
    }
}
