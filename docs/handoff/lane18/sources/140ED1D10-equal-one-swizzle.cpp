#include <emmintrin.h>

// Twelve integers, moved as one value.
struct Block
{
    __m128 v[3];
};

static __forceinline __m128i Min(__m128i a, __m128i b)
{
    const __m128i m = _mm_cmpgt_epi32(b, a);
    return _mm_or_si128(_mm_and_si128(a, m), _mm_andnot_si128(m, b));
}

static __forceinline __m128i Select(__m128i vMask, __m128i vTrue, __m128i vFalse)
{
    return _mm_or_si128(_mm_and_si128(vTrue, vMask), _mm_andnot_si128(vMask, vFalse));
}

static __forceinline void MinStream(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform)
{
    int* pEnd = pDest + nCount;
    nStepB &= sizeof(Block);
    if (bUniform)
    {
        const __m128 vB = _mm_loadu_ps((const float*)pB);
        while (pDest <= pEnd - 12)
        {
            __m128 r[3];
            r[0] = _mm_load_ps((const float*)(pA + 0));
            r[1] = _mm_load_ps((const float*)(pA + 4));
            r[2] = _mm_load_ps((const float*)(pA + 8));
            r[0] = _mm_castsi128_ps(Min(_mm_castps_si128(r[0]), _mm_castps_si128(vB)));
            r[1] = _mm_castsi128_ps(Min(_mm_castps_si128(r[1]), _mm_castps_si128(vB)));
            r[2] = _mm_castsi128_ps(Min(_mm_castps_si128(r[2]), _mm_castps_si128(vB)));
            pA += 12;
            *(Block*)pDest = *(const Block*)r;
            pDest += 12;
        }
    }
    else
    {
        while (pDest <= pEnd - 12)
        {
            __m128 a[3], b[3], r[3];
            a[0] = _mm_load_ps((const float*)(pA + 0));
            a[1] = _mm_load_ps((const float*)(pA + 4));
            a[2] = _mm_load_ps((const float*)(pA + 8));
            b[0] = _mm_load_ps((const float*)(pB + 0));
            b[1] = _mm_load_ps((const float*)(pB + 4));
            b[2] = _mm_load_ps((const float*)(pB + 8));
            r[0] = _mm_castsi128_ps(Min(_mm_castps_si128(a[0]), _mm_castps_si128(b[0])));
            r[1] = _mm_castsi128_ps(Min(_mm_castps_si128(a[1]), _mm_castps_si128(b[1])));
            r[2] = _mm_castsi128_ps(Min(_mm_castps_si128(a[2]), _mm_castps_si128(b[2])));
            pA += 12;
            pB = (const int*)((const char*)pB + nStepB);
            *(Block*)pDest = *(const Block*)r;
            pDest += 12;
        }
    }
    while (pDest <= pEnd - 4)
    {
        __m128 a[1];
        a[0] = _mm_loadu_ps((const float*)pA);
        __m128 b[1];
        b[0] = _mm_loadu_ps((const float*)pB);
        _mm_storeu_si128((__m128i*)pDest, Select(_mm_cmpgt_epi32(_mm_castps_si128(b[0]), _mm_castps_si128(a[0])), _mm_castps_si128(a[0]), _mm_castps_si128(b[0])));
        pA += 4;
        pB += 4;
        pDest += 4;
    }
    while (pDest < pEnd)
    {
        const __m128i b = _mm_cvtsi32_si128(*pB);
        const __m128i a = _mm_cvtsi32_si128(*pA);
        *pDest = _mm_cvtsi128_si32(Select(_mm_cmpgt_epi32(b, a), _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(a), _mm_castsi128_ps(a), 0xE4)), b));
        ++pA;
        ++pB;
        ++pDest;
    }
}

// Writes the smaller of each pair of integers of two streams of nCount integers. pB's stream steps by nStepB (-1 for twelve integers,
// 0 for the same twelve again); bUniform says that all of its integers are the same.
// 0x0000000140ED1D10
void sub_0000000140ED1D10(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform)
{
    MinStream(pDest, pA, pB, nCount, nStepB, bUniform);
}
