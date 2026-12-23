// Marks the finite values of a stream of floats (all bits set, else zero).
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED5AF0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5AF0

inline float Op_140EBF6C0(const float* pValue)
{
    const __m128 tInf = _mm_load_ss(&g_0000000142068548);
    const __m128 x = _mm_and_ps(_mm_load_ss(pValue), tInf);
    return _mm_cvtss_f32(_mm_cmpneq_ss(x, tInf));
}

// 0x0000000140EBF6C0
void sub_0000000140EBF6C0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED5AF0(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBF6C0(&pIn[0]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
