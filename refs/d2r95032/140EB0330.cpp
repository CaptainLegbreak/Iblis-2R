#include <xmmintrin.h>

// Fills a stream of two floats: compare for less or equal of each entry (first) and the value, entry by entry.
// pSrc is 16-byte aligned, pEnd is the end of pDst; the last incomplete vector is written float by float.
// 0x0000000140EB0330
void sub_0000000140EB0330(const float* pSrc, const float* pValue, float* pDst, float* pEnd)
{
    const __m128 tPair = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pValue);
    const __m128 tValue = _mm_movelh_ps(tPair, tPair);
    float* const pLast = pEnd - 4;
    for (; pDst <= pLast; pSrc += 4, pDst += 4)
        _mm_storeu_ps(pDst, _mm_cmple_ps(_mm_load_ps(pSrc), tValue));
    const __m128 tRest = _mm_cmple_ps(_mm_load_ps(pSrc), tValue);
    switch ((int)(pEnd - pDst))
    {
    case 3:
        _mm_store_ss(&pDst[2], _mm_shuffle_ps(tRest, tRest, _MM_SHUFFLE(2, 2, 2, 2)));
    case 2:
        _mm_store_ss(&pDst[1], _mm_shuffle_ps(tRest, tRest, _MM_SHUFFLE(1, 1, 1, 1)));
    case 1:
        _mm_store_ss(&pDst[0], tRest);
    }
}
