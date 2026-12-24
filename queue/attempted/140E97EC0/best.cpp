#include <emmintrin.h>

struct __declspec(align(16)) Float4_140E97E80
{
    float a[4];
};
extern const Float4_140E97E80 g_00000001415E6F80;   // 0x00000001415E6F80
extern const __m128i g_00000001415E6E90;   // 0x00000001415E6E90
extern const __m128i g_00000001416CEE30;   // 0x00000001416CEE30
extern const __m128i g_00000001415E6F90;   // 0x00000001415E6F90
extern const __m128i g_00000001415E6FA0;   // 0x00000001415E6FA0

template <bool bStream>
__forceinline void Put_140E97EC0(unsigned int* p, __m128i v)
{
    if (bStream)
        _mm_stream_ps((float*)p, _mm_castsi128_ps(v));
    else
        _mm_storeu_ps((float*)p, _mm_castsi128_ps(v));
}
template <bool bStream>
__forceinline void Quad_140E97EC0(unsigned int* p, __m128i vA, __m128i vSecond, __m128i vThird)
{
    Put_140E97EC0<bStream>(p, vA);
    Put_140E97EC0<bStream>(p + 4, _mm_add_epi32(vSecond, vA));
    Put_140E97EC0<bStream>(p + 8, _mm_add_epi32(vThird, vA));
}
template <bool bStream>
__forceinline void Fill_140E97EC0(unsigned int* pOut, unsigned int* pLast, unsigned int nQuads, __m128i vA, __m128i vB, __m128i vSecond, __m128i vThird, __m128i vStep)
{
    for (; pOut <= pLast; pOut += 24)
    {
        Quad_140E97EC0<bStream>(pOut, vA, vSecond, vThird);
        Quad_140E97EC0<bStream>(pOut + 12, vB, vSecond, vThird);
        vA = _mm_add_epi32(vA, vStep);
        vB = _mm_add_epi32(vB, vStep);
    }
    if (nQuads & 1)
        Quad_140E97EC0<bStream>(pOut, vA, vSecond, vThird);
}

// Writes 12 indices per quad (three vectors), two quads per step, from the base vertex; streaming stores when the
// output is 16-byte aligned.
// 0x0000000140E97EC0
void sub_0000000140E97EC0(void* pThis, unsigned int* pOut, unsigned int nQuads, unsigned int nBase)
{
    __m128i vSecond = g_00000001415E6F90;
    __m128i vThird = g_00000001415E6FA0;
    const __m128i vStep = _mm_castps_si128(_mm_load_ps(g_00000001415E6F80.a));
    __m128i vBase = _mm_set1_epi32(nBase);
    __m128i vA = _mm_add_epi32(vBase, g_00000001415E6E90);
    __m128i vB = _mm_add_epi32(vBase, g_00000001416CEE30);
    unsigned int* pLast = pOut + nQuads * 12 - 24;
    if (((unsigned long long)pOut & 0xF) == 0)
        Fill_140E97EC0<true>(pOut, pLast, nQuads, vA, vB, vSecond, vThird, vStep);
    else
        Fill_140E97EC0<false>(pOut, pLast, nQuads, vA, vB, vSecond, vThird, vStep);
}
