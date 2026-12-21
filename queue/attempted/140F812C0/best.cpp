// 0x0000000140F812C0  scales a run of values down by (index + 1) / total, clamps at zero, writes the result to one
// buffer and the result plus a second input to another; four at a time with SSE, then one at a time.

#include <xmmintrin.h>

// 0x0000000140F812C0
void sub_0000000140F812C0(float** ppIn, float** ppAdd, float** ppSum, float** ppScaled, unsigned int nTotal, unsigned int nIndex, unsigned int nCount)
{
    const float* pIn = *ppIn;
    const float* pAdd = *ppAdd;
    float* pSum = *ppSum;
    float* pScaled = *ppScaled;
    float* pEnd = pSum + nCount;
    float* pLast = pEnd;
    pLast -= 4;
    float fFactor = (float)(nIndex + 1) / (float)nTotal;
    __m128 vFactor = _mm_set1_ps(fFactor);
    for (; pSum <= pLast; pSum += 4)
    {
        __m128 v = _mm_loadu_ps(pIn);
        pIn += 4;
        __m128 vResult = _mm_max_ps(_mm_sub_ps(v, _mm_mul_ps(v, vFactor)), _mm_setzero_ps());
        _mm_storeu_ps(pScaled, vResult);
        _mm_storeu_ps(pSum, _mm_add_ps(vResult, _mm_loadu_ps(pAdd)));
        pAdd += 4;
        pScaled += 4;
    }
    for (; pSum < pEnd; ++pSum)
    {
        __m128 v = _mm_load_ss(pIn++);
        __m128 vResult = _mm_max_ss(_mm_sub_ss(v, _mm_mul_ss(v, vFactor)), _mm_setzero_ps());
        _mm_store_ss(pScaled++, vResult);
        _mm_store_ss(pSum, _mm_add_ss(vResult, _mm_load_ss(pAdd++)));
    }
}
