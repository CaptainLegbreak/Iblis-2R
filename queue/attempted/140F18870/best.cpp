// Expands each source pair's second value into three 4-int vectors (the value broadcast and added to three
// base vectors), writing them with streaming stores; two pairs per step, then one at a time.
#include <xmmintrin.h>
#include <emmintrin.h>

struct Expander_140F18870
{
    const float* pBases;                        // 0x00: three vectors of four ints
};

struct Pair_140F18870
{
    int nFirst;                                 // 0x00
    int nValue;                                 // 0x04
};

// 0x0000000140F18870
void sub_0000000140F18870(Expander_140F18870* pThis, const Pair_140F18870* pSource, float* pDest, unsigned int nCount)
{
    float* pEnd = pDest + nCount * 12;
    const float* pBases = pThis->pBases;
    __m128i vBase0 = _mm_castps_si128(_mm_loadu_ps(pBases));
    __m128i vBase1 = _mm_castps_si128(_mm_loadu_ps(pBases + 4));
    __m128i vBase2 = _mm_castps_si128(_mm_loadu_ps(pBases + 8));

    for (; pDest <= pEnd - 24; pDest += 24)
    {
        __m128 vPairs = _mm_loadu_ps((const float*)pSource);
        pSource += 2;
        __m128i vFirst = _mm_castps_si128(_mm_shuffle_ps(vPairs, vPairs, 0x55));
        __m128i vSecond = _mm_castps_si128(_mm_shuffle_ps(vPairs, vPairs, 0xFF));
        _mm_stream_ps(pDest, _mm_castsi128_ps(_mm_add_epi32(vFirst, vBase0)));
        _mm_stream_ps(pDest + 4, _mm_castsi128_ps(_mm_add_epi32(vFirst, vBase1)));
        _mm_stream_ps(pDest + 8, _mm_castsi128_ps(_mm_add_epi32(vFirst, vBase2)));
        _mm_stream_ps(pDest + 12, _mm_castsi128_ps(_mm_add_epi32(vSecond, vBase0)));
        _mm_stream_ps(pDest + 16, _mm_castsi128_ps(_mm_add_epi32(vSecond, vBase1)));
        _mm_stream_ps(pDest + 20, _mm_castsi128_ps(_mm_add_epi32(vSecond, vBase2)));
    }

    for (; pDest < pEnd; pDest += 12)
    {
        __m128i vValue = _mm_set1_epi32(pSource->nValue);
        ++pSource;
        _mm_stream_ps(pDest, _mm_castsi128_ps(_mm_add_epi32(vValue, vBase0)));
        _mm_stream_ps(pDest + 4, _mm_castsi128_ps(_mm_add_epi32(vValue, vBase1)));
        _mm_stream_ps(pDest + 8, _mm_castsi128_ps(_mm_add_epi32(vValue, vBase2)));
    }
    _mm_sfence();
}
