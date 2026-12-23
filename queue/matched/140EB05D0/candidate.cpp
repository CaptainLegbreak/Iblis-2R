#include <xmmintrin.h>

// Fills a stream of four floats: compare for less or equal of each entry (first) and the value, entry by entry.
// pSrc is 16-byte aligned, pEnd is the end of pDst.
// 0x0000000140EB05D0
void sub_0000000140EB05D0(const float* pSrc, const float* pValue, float* pDst, float* pEnd)
{
    const __m128 tValue = _mm_loadu_ps(pValue);
    for (; pDst <= pEnd - 4; pSrc += 4, pDst += 4)
        _mm_storeu_ps(pDst, _mm_cmple_ps(_mm_load_ps(pSrc), tValue));
}
