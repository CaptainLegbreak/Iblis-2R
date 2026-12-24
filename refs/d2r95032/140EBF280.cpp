// Absolute values of a stream of floats.
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED43C0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED43C0

inline float Op_140EBF280(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    return _mm_cvtss_f32(x);
}

// 0x0000000140EBF280
void sub_0000000140EBF280(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED43C0(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBF280(&pIn[0]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
