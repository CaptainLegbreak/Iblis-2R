#include <emmintrin.h>
// Adapted from matched neighbour 140EBAC50 (reciprocal sqrt stream to the target operation).
extern float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED2170(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2170
inline float Op_140EBABD0(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    __m128 r = _mm_rsqrt_ss(x);
    __m128 tInf = _mm_set_ss(g_0000000142068548);
    r = _mm_add_ss(r, _mm_and_ps(_mm_cmpeq_ps(x, tInf), x));
    __m128 res = _mm_mul_ss(r, x);
    return _mm_cvtss_f32(_mm_and_ps(res, _mm_cmpneq_ps(_mm_setzero_ps(), x)));
}
// 0x0000000140EBABD0
void sub_0000000140EBABD0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED2170(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBABD0(&pIn[0]);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
