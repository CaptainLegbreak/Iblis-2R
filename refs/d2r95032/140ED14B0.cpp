// Marks the finite values of a stream of 4-float vectors (all bits set, else zero).
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED5AF0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5AF0

inline float Op_140ED14B0(const float* pValue)
{
    const __m128 tInf = _mm_load_ss(&g_0000000142068548);
    const __m128 x = _mm_and_ps(_mm_load_ss(pValue), tInf);
    return _mm_cvtss_f32(_mm_cmpneq_ss(x, tInf));
}

// 0x0000000140ED14B0
void sub_0000000140ED14B0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED5AF0(pOut, pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140ED14B0(&pIn[0]);
        pOut[1] = Op_140ED14B0(&pIn[1]);
        pOut[2] = Op_140ED14B0(&pIn[2]);
        pOut[3] = Op_140ED14B0(&pIn[3]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
