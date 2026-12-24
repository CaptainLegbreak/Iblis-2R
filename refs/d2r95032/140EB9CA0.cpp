#include <emmintrin.h>

// The packed form, over nCount floats: nStepB is -1 when pB is an array and 0 when it is one value, bUniform says that
// all of that value's components are the same. (nStepB as unsigned int, as its definition has it.)
void sub_0000000140ED1A30(float* pDest, const float* pA, const float* pB, unsigned int nCount, unsigned int nStepB, bool bUniform);   // 0x0000000140ED1A30

static __forceinline float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// Writes the smaller of two streams of floats, each with its own byte stride; pB's may be 0 for one value. Packed
// streams go to the packed form.
// 0x0000000140EB9CA0
void sub_0000000140EB9CA0(float* pDest, unsigned int nDestStride, const float* pA, unsigned int nStrideA, const float* pB,
                          unsigned int nStrideB, unsigned int nCount)
{
    if (nStrideA == sizeof(float) && (nStrideB == 0 || nStrideB == sizeof(float)))
    {
        const int nStep = nStrideB ? -1 : 0;
        // the same uniform test as the 2-float form (0x140EB9DA0), with nothing past the first component to compare
        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (int i = 1; i < 1; ++i)
                if (((const int*)pB)[0] != ((const int*)pB)[i])
                    bUniform = false;
        sub_0000000140ED1A30(pDest, pA, pB, nCount, nStep, bUniform);
        return;
    }
    const float* pEnd = (const float*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {
        pDest[0] = Min(pA[0], pB[0]);
        pDest = (float*)((char*)pDest + nDestStride);
        pA = (const float*)((const char*)pA + nStrideA);
        pB = (const float*)((const char*)pB + nStrideB);
    }
}
