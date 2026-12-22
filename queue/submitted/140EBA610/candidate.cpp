#include <emmintrin.h>

// The packed form, over nCount integers: nStepB is all ones when pB is an array and 0 when it is one value, bUniform says
// that all of that value's components are the same.
void sub_0000000140ED1D10(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform);   // 0x0000000140ED1D10

static __forceinline __m128i Load(int n)
{
    return _mm_cvtsi32_si128(n);
}

static __forceinline __m128i Select(__m128i vMask, __m128i vTrue, __m128i vFalse)
{
    return _mm_or_si128(_mm_and_si128(vTrue, vMask), _mm_andnot_si128(vMask, vFalse));
}

static __forceinline int Min(const int& a, const int& b)
{
    return _mm_cvtsi128_si32(Select(_mm_cmpgt_epi32(Load(b), Load(a)), Load(a), Load(b)));
}

// Writes the smaller of each component of two streams of 3-integer vectors, each with its own byte stride; pB's may be 0
// for one value. Packed streams go to the packed form.
// 0x0000000140EBA610
void sub_0000000140EBA610(int* pDest, unsigned int nDestStride, const int* pA, unsigned int nStrideA, const int* pB,
                          unsigned int nStrideB, unsigned int nCount)
{
    if (nStrideA == sizeof(int) * 3 && (nStrideB == sizeof(int) * 3 || nStrideB == 0))
    {
        const unsigned int nStep = nStrideB ? 0xFFFFFFFF : 0;
        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (int i = 0; i < 3 - 1; ++i)
                bUniform &= pB[0] == pB[i + 1];
        sub_0000000140ED1D10(pDest, pA, pB, nCount * 3, nStep, bUniform);
        return;
    }
    const int* pEnd = (const int*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {
        for (unsigned int i = 0; i < 3; ++i)
            pDest[i] = Min(pA[i], pB[i]);
        pA = (const int*)((const char*)pA + nStrideA);
        pB = (const int*)((const char*)pB + nStrideB);
        pDest = (int*)((char*)pDest + nDestStride);
    }
}
