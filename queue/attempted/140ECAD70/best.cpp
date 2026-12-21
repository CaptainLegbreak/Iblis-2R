// 0x0000000140ECAD70  writes the length of each 3-float vector in a strided input to a strided output; packed inputs
// and outputs go four at a time with SSE.

#include <xmmintrin.h>
#include <cmath>

// 0x0000000140ECAD70
void sub_0000000140ECAD70(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    char* pDest = (char*)pOut;
    char* pEnd = pDest + nOutStride * nCount;
    const char* pSource = (const char*)pIn;
    if (nCount >= 4 && nInStride == 12 && nOutStride == 4)
    {
        for (; pDest <= pEnd - 16; pDest += 16)
        {
            __m128 v0 = _mm_loadu_ps((const float*)pSource);
            __m128 v1 = _mm_loadu_ps((const float*)pSource + 4);
            __m128 v2 = _mm_loadu_ps((const float*)pSource + 8);
            pSource += 48;
            v1 = _mm_mul_ps(v1, v1);
            v0 = _mm_mul_ps(v0, v0);
            v2 = _mm_mul_ps(v2, v2);
            __m128 a = _mm_shuffle_ps(v0, v1, 0x49);
            __m128 b = _mm_shuffle_ps(v1, v2, 0x9E);
            __m128 sum = _mm_add_ps(_mm_shuffle_ps(a, b, 0xD8), _mm_shuffle_ps(v0, b, 0x8C));
            sum = _mm_add_ps(sum, _mm_shuffle_ps(a, v2, 0xCD));
            _mm_storeu_ps((float*)pDest, _mm_sqrt_ps(sum));
        }
    }
    for (; pDest < pEnd; pDest += nOutStride)
    {
        const float* pVector = (const float*)pSource;
        float fSum = 0.0f;
        fSum += pVector[0] * pVector[0];
        fSum += pVector[1] * pVector[1];
        fSum += pVector[2] * pVector[2];
        pSource += nInStride;
        *(float*)pDest = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSum)));
    }
}
