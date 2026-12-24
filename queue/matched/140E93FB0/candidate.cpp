// Converts 16-bit unsigned normalised values to floats in [0, 1]: four at a time through an SSE vector, then one
// at a time for the rest.

#include <xmmintrin.h>

// 0x0000000140E93FB0
void sub_0000000140E93FB0(const unsigned short* pSrc, float* pDst, unsigned int nCount)
{
    const float fScale = 1.0f / 65535.0f;
    const unsigned short* pEnd = pSrc + nCount;
    for (; pSrc <= pEnd - 4; pSrc += 4, pDst += 4)
    {
        __m128 v;
        v.m128_f32[0] = pSrc[0] * fScale;
        v.m128_f32[1] = pSrc[1] * fScale;
        v.m128_f32[2] = pSrc[2] * fScale;
        v.m128_f32[3] = pSrc[3] * fScale;
        _mm_storeu_ps(pDst, v);
    }
#pragma loop(no_vector)
    for (; pSrc < pEnd; ++pSrc, ++pDst)
        *pDst = *pSrc * fScale;
}
