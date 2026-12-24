// Fast reciprocals of a stream of 4-float vectors.
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED4320(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED4320

inline float Op_140ED0860(const float* pValue)
{
    const __m128 x = _mm_load_ss(pValue);
    return _mm_cvtss_f32(_mm_rcp_ss(x));
}

// 0x0000000140ED0860
void sub_0000000140ED0860(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED4320(pOut, pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140ED0860(&pIn[0]);
        pOut[1] = Op_140ED0860(&pIn[1]);
        pOut[2] = Op_140ED0860(&pIn[2]);
        pOut[3] = Op_140ED0860(&pIn[3]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
