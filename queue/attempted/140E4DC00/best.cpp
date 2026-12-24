// Element-wise signed 32-bit maximum of two int arrays using SSE2 (no SSE4.1 pmaxsd).
// The second operand is either one broadcast vector or advanced by a masked step per 12 lanes.

#include <emmintrin.h>

static __forceinline __m128i Max_140E4DC00(__m128i a, __m128i b)
{
    __m128i m = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_andnot_si128(m, b), _mm_and_si128(m, a));
}

// 0x0000000140E4DC00
void sub_0000000140E4DC00(int* pDst, const int* pA, const int* pB, unsigned int nCount, int nStep, bool bBroadcast)
{
    unsigned int nStepBytes = nStep & 0x30;
    int* pEnd = pDst + nCount;
    if (bBroadcast)
    {
        __m128i b = _mm_castps_si128(_mm_loadu_ps((const float*)(pB)));
        for (; pDst <= pEnd - 12; pDst += 12, pA += 12)
        {
            __m128i a0 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA))), b);
            __m128i a1 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA + 4))), b);
            __m128i a2 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA + 8))), b);
            _mm_storeu_ps((float*)(pDst), _mm_castsi128_ps(a0));
            _mm_storeu_ps((float*)(pDst + 4), _mm_castsi128_ps(a1));
            _mm_storeu_ps((float*)(pDst + 8), _mm_castsi128_ps(a2));
        }
    }
    else
    {
        for (; pDst <= pEnd - 12; pDst += 12, pA += 12)
        {
            __m128i a0 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA))), _mm_castps_si128(_mm_loadu_ps((const float*)(pB))));
            __m128i a1 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA + 4))), _mm_castps_si128(_mm_loadu_ps((const float*)(pB + 4))));
            __m128i a2 = Max_140E4DC00(_mm_castps_si128(_mm_loadu_ps((const float*)(pA + 8))), _mm_castps_si128(_mm_loadu_ps((const float*)(pB + 8))));
            _mm_storeu_ps((float*)(pDst), _mm_castsi128_ps(a0));
            _mm_storeu_ps((float*)(pDst + 4), _mm_castsi128_ps(a1));
            _mm_storeu_ps((float*)(pDst + 8), _mm_castsi128_ps(a2));
            pB = (const int*)((const char*)pB + nStepBytes);
        }
    }
    for (; pDst <= pEnd - 4; pDst += 4, pA += 4, pB += 4)
    {
        __m128i a = _mm_castps_si128(_mm_loadu_ps((const float*)(pA)));
        __m128i b = _mm_castps_si128(_mm_loadu_ps((const float*)(pB)));
        _mm_storeu_si128((__m128i*)pDst, Max_140E4DC00(a, b));
    }
    for (; pDst < pEnd; ++pDst, ++pA, ++pB)
    {
        __m128i a = _mm_cvtsi32_si128(*pA);
        __m128i b = _mm_cvtsi32_si128(*pB);
        *pDst = _mm_cvtsi128_si32(Max_140E4DC00(a, b));
    }
}
