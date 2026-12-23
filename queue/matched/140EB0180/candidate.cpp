#include <xmmintrin.h>

// Fills a stream of four floats: compare for less of the value (first) and each entry, entry by entry.
// pSrc is 16-byte aligned, pEnd is the end of pDst.
// 0x0000000140EB0180
void sub_0000000140EB0180(const float* pSrc, const float* pValue, float* pDst, float* pEnd)
{
    const __m128 tValue = _mm_loadu_ps(pValue);
    for (; pDst <= pEnd - 4; pSrc += 4, pDst += 4)
        _mm_storeu_ps(pDst, _mm_cmplt_ps(tValue, _mm_load_ps(pSrc)));
}
