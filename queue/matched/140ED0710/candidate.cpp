// Reciprocals of a stream of 4-float vectors (one Newton step on rcpss, skipped where the value or the first guess is zero).
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED4170(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED4170

inline float Op_140ED0710(const float* pValue, __m128 tZero)
{
    __m128 x[1] = {_mm_load_ss(pValue)};
    const __m128 r = _mm_rcp_ss(x[0]);
    const __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(x[0], tZero), _mm_cmpneq_ss(r, tZero));
    const __m128 t = _mm_mul_ss(_mm_mul_ss(x[0], r), r);
    return _mm_cvtss_f32(_mm_sub_ss(_mm_add_ss(r, r), _mm_and_ps(tMask, t)));
}

// 0x0000000140ED0710
void sub_0000000140ED0710(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED4170(pOut, pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tZero = _mm_setzero_ps();
    do
    {
        pOut[0] = Op_140ED0710(&pIn[0], tZero);
        pOut[1] = Op_140ED0710(&pIn[1], tZero);
        pOut[2] = Op_140ED0710(&pIn[2], tZero);
        pOut[3] = Op_140ED0710(&pIn[3], tZero);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
