// Fractions of a stream of 2-float vectors: x minus its floor (rounded by adding 2^23, then corrected).
// Packed 8-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5040(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5040

inline float Op_140EC4AE0(const float* pValue, __m128 tTwoBig, __m128 tMinusOne, __m128 tBig)
{
    __m128 x[1] = {_mm_load_ss(pValue)};
    __m128 r[1] = {_mm_add_ss(_mm_sub_ss(_mm_add_ss(x[0], tBig), tTwoBig), tBig)};
    const __m128 tFix = _mm_and_ps(_mm_cmplt_ss(x[0], r[0]), tMinusOne);
    return _mm_cvtss_f32(_mm_sub_ss(x[0], _mm_add_ss(r[0], tFix)));
}

// 0x0000000140EC4AE0
void sub_0000000140EC4AE0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 8)
    {
        sub_0000000140ED5040(pOut, pIn, nCount * 2);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tTwoBig = _mm_set_ss(16777216.0f);
    const __m128 tMinusOne = _mm_set_ss(-1.0f);
    const __m128 tBig = _mm_set_ss(8388608.0f);
    do
    {
        pOut[0] = Op_140EC4AE0(&pIn[0], tTwoBig, tMinusOne, tBig);
        pOut[1] = Op_140EC4AE0(&pIn[1], tTwoBig, tMinusOne, tBig);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
