// Clamps a stream of 3-float vectors to 0..1.
// Packed 12-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5820(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5820

inline float Op_140ECA9F0(const float* pValue, __m128 tZero, __m128 tOne)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(pValue), tZero), tOne));
}

// 0x0000000140ECA9F0
void sub_0000000140ECA9F0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 12)
    {
        sub_0000000140ED5820(pOut, pIn, nCount * 3);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tZero = _mm_setzero_ps();
    const __m128 tOne = _mm_set_ss(1.0f);
    do
    {
        pOut[0] = Op_140ECA9F0(&pIn[0], tZero, tOne);
        pOut[1] = Op_140ECA9F0(&pIn[1], tZero, tOne);
        pOut[2] = Op_140ECA9F0(&pIn[2], tZero, tOne);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
