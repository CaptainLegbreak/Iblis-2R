// Fast reciprocal square roots of a stream of 4-float vectors (|x| taken first).
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED2620(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2620

inline float Op_140ECB340(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    return _mm_cvtss_f32(_mm_rsqrt_ss(x));
}

// 0x0000000140ECB340
void sub_0000000140ECB340(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED2620(pOut, pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        for (unsigned int i = 0; i < 4; ++i)
            pOut[i] = Op_140ECB340(&pIn[i]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
