// Fractions of a stream of 4-float vectors with the sign of the value: x minus its integer part, zero from 2^31 on.
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern const __m128 g_00000001418256F0;   // 0x00000001418256F0
void sub_0000000140ED52F0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED52F0

inline float Op_140ED0DA0(const float* pValue, __m128 tLimit, __m128 tAbs)
{
    __m128 x[1] = {_mm_load_ss(pValue)};
    const __m128 tMask = _mm_cmplt_ss(_mm_and_ps(x[0], tAbs), tLimit);
    const __m128 t = _mm_cvtsi32_ss(x[0], _mm_cvttss_si32(x[0]));
    return _mm_cvtss_f32(_mm_and_ps(_mm_sub_ss(x[0], t), tMask));
}

// 0x0000000140ED0DA0
void sub_0000000140ED0DA0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED52F0(pOut, pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tLimit = _mm_load_ps((const float*)&g_00000001418256F0);
    const __m128 tAbs = _mm_castsi128_ps(_mm_cvtsi32_si128(0x7FFFFFFF));
    do
    {
        pOut[0] = Op_140ED0DA0(&pIn[0], tLimit, tAbs);
        pOut[1] = Op_140ED0DA0(&pIn[1], tLimit, tAbs);
        pOut[2] = Op_140ED0DA0(&pIn[2], tLimit, tAbs);
        pOut[3] = Op_140ED0DA0(&pIn[3], tLimit, tAbs);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
