// Reciprocal square roots of a stream of 3-float vectors (one Newton step on rsqrtss, |x| taken first; zero and
// infinity skip the correction); packed 12-byte output strides go to the contiguous version.
#include <emmintrin.h>
extern const float g_0000000142068548;   // 0x0000000142068548
void sub_0000000140ED2270(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2270

inline float ReciprocalSqrt_140EC5510(const float* pValue, __m128 tZero, __m128 tThree, __m128 tHalf)
{
    __m128 x = _mm_load_ss(pValue);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    __m128 r = _mm_rsqrt_ss(x);
    const __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(x, _mm_load_ss(&g_0000000142068548)), _mm_cmpneq_ss(x, tZero));
    const __m128 t = _mm_mul_ss(_mm_mul_ss(x, r), r);
    return _mm_cvtss_f32(_mm_mul_ss(_mm_mul_ss(r, tHalf), _mm_sub_ss(tThree, _mm_and_ps(tMask, t))));
}

// 0x0000000140EC5510
void sub_0000000140EC5510(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 12)
    {
        sub_0000000140ED2270(pOut, pIn, nCount * 3);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tZero = _mm_setzero_ps();
    const __m128 tThree = _mm_set_ss(3.0f);
    const __m128 tHalf = _mm_set_ss(0.5f);
    do
    {
        pOut[0] = ReciprocalSqrt_140EC5510(&pIn[0], tZero, tThree, tHalf);
        pOut[1] = ReciprocalSqrt_140EC5510(&pIn[1], tZero, tThree, tHalf);
        pOut[2] = ReciprocalSqrt_140EC5510(&pIn[2], tZero, tThree, tHalf);
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
