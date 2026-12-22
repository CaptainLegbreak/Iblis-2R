#include <xmmintrin.h>
#include <emmintrin.h>

__forceinline float FastRSqrt_140EC5060(float f)
{
    __m128 v = _mm_load_ss(&f);
    __m128 r = _mm_rsqrt_ss(v);
    __declspec(align(16)) float a[4]; _mm_store_si128((__m128i*)a, _mm_cvtsi32_si128(0x7F800000)); const __m128 tInf = _mm_load_ss(a);
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(v, tInf), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 t = _mm_and_ps(tMask, _mm_mul_ss(_mm_mul_ss(v, r), r));
    return _mm_cvtss_f32(_mm_mul_ss(_mm_mul_ss(r, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), t)));
}

// Normalises an array of two-float vectors; groups of four at a time when both arrays are packed.
// 0x0000000140EC5060
void sub_0000000140EC5060(char* pOut, unsigned int nOutStride, const char* pIn, unsigned int nInStride, unsigned int nCount)
{
    char* pEnd = pOut + nOutStride * nCount;
    char* const pAll = pEnd;
    if (nCount >= 4 && nInStride == 8 && nOutStride == 8)
    {
        pEnd -= 32;
        while (pOut <= pEnd)
        {
            __m128 a = _mm_loadu_ps((const float*)pIn);
            __m128 b = _mm_loadu_ps((const float*)pIn + 4);
            
            __m128 aa = _mm_mul_ps(a, a);
            __m128 bb = _mm_mul_ps(b, b);
            __m128 r = _mm_rsqrt_ps(_mm_add_ps(_mm_shuffle_ps(aa, bb, 0xDD), _mm_shuffle_ps(aa, bb, 0x88)));
            _mm_storeu_ps((float*)pOut, _mm_mul_ps(_mm_unpacklo_ps(r, r), a));
            _mm_storeu_ps((float*)(pOut + 16), _mm_mul_ps(_mm_unpackhi_ps(r, r), b));
            pOut += 32;
        }
    }
    while (pOut < pAll)
    {
        const float x = ((const float*)pIn)[0];
        const float y = ((const float*)pIn)[1];
        pIn += nInStride;
        const float f = FastRSqrt_140EC5060(x * x + y * y);
        ((float*)pOut)[0] = x * f;
        ((float*)pOut)[1] = y * f;
        pOut += nOutStride;
    }
}
