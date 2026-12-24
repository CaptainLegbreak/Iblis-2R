#include <xmmintrin.h>
void sub_0000000140E25B50(int nCount, float* pDest, const float* pEnd, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep);   // 0x0000000140E25B50

inline __m128 Spread_140E2AC90(const float* p)
{
    const __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p);
    return _mm_movelh_ps(v, v);
}

struct __declspec(align(32)) Splat_140E2AC90
{
    __m128 aFirst[3];
    __m128 aSecond[3];
};

// Runs the kernel over groups of four pairs of floats; an operand with no step is spread over a block of its own.
// 0x0000000140E2AC90
void sub_0000000140E2AC90(int nCount, float* pDest, int nWidth, int nLength, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep)
{
    Splat_140E2AC90 tSplat;
    const float*& pFrom = pFirst;
    if (nWidth == 8)
    {
        if (!nFirstStep)
        {
            const __m128 vValue = Spread_140E2AC90(pFrom);
            tSplat.aFirst[0] = vValue;
            tSplat.aFirst[1] = vValue;
            tSplat.aFirst[2] = vValue;
            pFrom = (const float*)tSplat.aFirst;
        }
        if (!nSecondStep && pSecond)
        {
            const __m128 vValue = Spread_140E2AC90(pSecond);
            tSplat.aSecond[0] = vValue;
            tSplat.aSecond[1] = vValue;
            tSplat.aSecond[2] = vValue;
            pSecond = (const float*)tSplat.aSecond;
        }
        sub_0000000140E25B50(nCount, pDest, pDest + (unsigned int)(nLength * 2), pFrom, nFirstStep ? 48 : 0, pSecond, nSecondStep ? 48 : 0);
    }
}
