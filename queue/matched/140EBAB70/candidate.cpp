// Square roots of a stream of floats (|x| taken first).
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED2090(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2090

inline float Op_140EBAB70(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    return _mm_cvtss_f32(_mm_sqrt_ss(x));
}

// 0x0000000140EBAB70
void sub_0000000140EBAB70(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED2090(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBAB70(&pIn[0]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
