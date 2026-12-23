// Marks the infinite values of a stream of floats (all bits set, else zero).
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED5BD0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5BD0

inline float Op_140EBF720(const float* pValue, __m128 tAbs)
{
    const __m128 x = _mm_and_ps(_mm_load_ss(pValue), tAbs);
    return _mm_cvtss_f32(_mm_cmpeq_ss(x, _mm_load_ss(&g_0000000142068548)));
}

// 0x0000000140EBF720
void sub_0000000140EBF720(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED5BD0(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tAbs = _mm_castsi128_ps(_mm_cvtsi32_si128(0x7FFFFFFF));
    do
    {
        pOut[0] = Op_140EBF720(&pIn[0], tAbs);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
