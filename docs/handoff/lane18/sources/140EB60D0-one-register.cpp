#include <emmintrin.h>

// The packed forms, over nCount integers: nStepB is all ones when pB is an array and 0 when it is one value, bUniform says
// that all of that value's components are the same.
void sub_0000000140ED1D10(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform);   // 0x0000000140ED1D10
void sub_0000000140ED1ED0(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform);   // 0x0000000140ED1ED0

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

static __forceinline int Max(const int& a, const int& b)
{
    return _mm_cvtsi128_si32(Select(_mm_cmplt_epi32(Load(b), Load(a)), Load(a), Load(b)));
}

// One operation over two streams of vectors of N integers, each with its own byte stride; pB's may be 0 for one value.
template <int (*Op)(const int&, const int&), void (*Packed)(int*, const int*, const int*, unsigned int, unsigned int, bool), unsigned int N>
static __forceinline void Stream(int* pDest, unsigned int nDestStride, const int* pA, unsigned int nStrideA, const int* pB,
                                 unsigned int nStrideB, unsigned int nCount)
{
    if (nStrideA == sizeof(int) * N && (nStrideB == sizeof(int) * N || nStrideB == 0))
    {
        const int nStep = nStrideB ? -1 : 0;
        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (unsigned int i = 1; i < N; ++i)
                if (pB[0] != pB[i])
                    bUniform = false;
        Packed(pDest, pA, pB, nCount * N, nStep, bUniform);
        return;
    }
    const int* pEnd = (const int*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {
        for (unsigned int i = 0; i < N; ++i)
            pDest[i] = Op(pA[i], pB[i]);
        pA = (const int*)((const char*)pA + nStrideA);
        pB = (const int*)((const char*)pB + nStrideB);
        pDest = (int*)((char*)pDest + nDestStride);
    }
}

// Runs operation 27 (smallest) or 28 (largest) over two streams of 2-integer vectors. A stream with stride 0 is one value: it goes
// second, spread over a buffer.
// 0x0000000140EB60D0
void sub_0000000140EB60D0(int nOperation, int* pDest, unsigned int nDestStride, unsigned int nCount, const int* pA, unsigned int nStrideA,
                          const int* pB, unsigned int nStrideB)
{
    __declspec(align(32)) float aValue[12];
    if (pB)
    {
        if (nStrideA == 0)
        {
            const int* p = pA;
            pA = pB;
            pB = p;
            const unsigned int n = nStrideA;
            nStrideA = nStrideB;
            nStrideB = n;
        }
        if (nStrideB == 0)
        {
            const __m128 t = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pB);
            const __m128 v = _mm_movelh_ps(t, t);
            _mm_store_ps(aValue, v);
            _mm_store_ps(aValue + 4, v);
            _mm_store_ps(aValue + 8, v);
            pB = (const int*)aValue;
        }
    }
    switch (nOperation)
    {
    case 27:
        Stream<Min, sub_0000000140ED1D10, 2>(pDest, nDestStride, pA, nStrideA, pB, nStrideB, nCount);
        break;
    case 28:
        Stream<Max, sub_0000000140ED1ED0, 2>(pDest, nDestStride, pA, nStrideA, pB, nStrideB, nCount);
        break;
    }
}
