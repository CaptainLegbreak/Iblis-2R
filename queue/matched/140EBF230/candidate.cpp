// Fast reciprocals of a stream of floats.
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED4320(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED4320

inline float Op_140EBF230(const float* pValue)
{
    const __m128 x = _mm_load_ss(pValue);
    return _mm_cvtss_f32(_mm_rcp_ss(x));
}

// 0x0000000140EBF230
void sub_0000000140EBF230(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED4320(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBF230(&pIn[0]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
