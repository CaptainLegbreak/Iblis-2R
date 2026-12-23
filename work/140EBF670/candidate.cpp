#include <emmintrin.h>
// 0x0000000140EBF670
void sub_0000000140EBF670(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tZero = _mm_setzero_ps();
    do
    {
        __m128 x = _mm_load_ss(&pIn[0]);
        x = _mm_mul_ss(x, x);
        x = _mm_add_ss(x, tZero);
        pOut[0] = _mm_cvtss_f32(_mm_sqrt_ss(x));
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
