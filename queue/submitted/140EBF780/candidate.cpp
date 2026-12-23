// Square roots of a stream of 2-float vectors (|x| taken first).
// Packed 8-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED2090(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2090

inline float Op_140EBF780(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    return _mm_cvtss_f32(_mm_sqrt_ss(x));
}

// 0x0000000140EBF780
void sub_0000000140EBF780(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 8)
    {
        sub_0000000140ED2090(pOut, pIn, nCount * 2);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBF780(&pIn[0]);
        pOut[1] = Op_140EBF780(&pIn[1]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
