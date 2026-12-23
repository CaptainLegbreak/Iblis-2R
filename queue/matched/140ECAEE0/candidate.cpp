// Marks the infinite values of a stream of 3-float vectors (all bits set, else zero).
// Packed 12-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED5BD0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5BD0

inline float Op_140ECAEE0(const float* pValue, __m128 tAbs)
{
    const __m128 x = _mm_and_ps(_mm_load_ss(pValue), tAbs);
    return _mm_cvtss_f32(_mm_cmpeq_ss(x, _mm_load_ss(&g_0000000142068548)));
}

// 0x0000000140ECAEE0
void sub_0000000140ECAEE0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 12)
    {
        sub_0000000140ED5BD0(pOut, pIn, nCount * 3);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tAbs = _mm_castsi128_ps(_mm_cvtsi32_si128(0x7FFFFFFF));
    do
    {
        pOut[0] = Op_140ECAEE0(&pIn[0], tAbs);
        pOut[1] = Op_140ECAEE0(&pIn[1], tAbs);
        pOut[2] = Op_140ECAEE0(&pIn[2], tAbs);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
