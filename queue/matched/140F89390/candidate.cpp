#include <emmintrin.h>
struct Pair_140F89390 { unsigned int x, y; };
template <class T> struct Stream_140F89390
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
template <int N> __forceinline I Right(const I& a) { return I(_mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(a.m), N))); }
template <int N> __forceinline unsigned int Right(const unsigned int a) { return a >> N; }
__forceinline I& operator&=(I& a, const I& b) { a.m = _mm_and_ps(a.m, b.m); return a; }
__forceinline I& operator|=(I& a, const I& b) { a.m = _mm_or_ps(a.m, b.m); return a; }
struct Two { I x, y; };
__forceinline void Both(Two& v, const I& m16, const I& m8, const I& m4, const I& m2, const I& m1)
{
    v.x |= Right<1>(v.x); v.y |= Right<1>(v.y); v.x &= m2; v.y &= m2;
    v.x |= Right<2>(v.x); v.y |= Right<2>(v.y); v.x &= m4; v.y &= m4;
    v.x |= Right<4>(v.x); v.y |= Right<4>(v.y); v.x &= m8; v.y &= m8;
    v.x |= Right<8>(v.x); v.y |= Right<8>(v.y); v.x &= m16; v.y &= m16;
}
template <class T> __forceinline T Gather(T v)
{
    v = v & T(0x55555555u);
    v = (v | Right<1>(v)) & T(0x33333333u);
    v = (v | Right<2>(v)) & T(0x0F0F0F0Fu);
    v = (v | Right<4>(v)) & T(0x00FF00FFu);
    v = (v | Right<8>(v)) & T(0xFFFFu);
    return v;
}
// Takes the even and the odd bits of a number apart into two numbers.
// 0x0000000140F89390
void sub_0000000140F89390(const Stream_140F89390<Pair_140F89390>* pOut, const Stream_140F89390<const unsigned int>* pIn)
{
    Pair_140F89390* p = pOut->Begin();
    Pair_140F89390* const pEnd = pOut->End();
    const unsigned int* q = pIn->Begin();
    for (; p <= pEnd - 4; p += 4, q += 4)
    {
        const I m16(0xFFFFu), m8(0x00FF00FFu), m4(0x0F0F0F0Fu), m2(0x33333333u), m1(0x55555555u);
        const I v = _mm_loadu_ps((const float*)q);
        Two t; t.x = v; t.y = v; t.x &= m1; t.y = Right<1>(t.y); t.y &= m1; Both(t, m16, m8, m4, m2, m1);
        _mm_storeu_ps((float*)p, _mm_unpacklo_ps(t.x.m, t.y.m));
        _mm_storeu_ps((float*)(p + 2), _mm_unpackhi_ps(t.x.m, t.y.m));
    }
    for (; p < pEnd; ++p, ++q)
    {
        const unsigned int v = *q; const unsigned int y = Gather(v >> 1); const unsigned int x = Gather(v); const unsigned int t[4] = { x, y };
        *p = *(const Pair_140F89390*)t;
    }
}
