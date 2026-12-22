#include <xmmintrin.h>
void sub_0000000140EA9E20(int nCount, float* pDest, const float* pEnd, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep);   // 0x0000000140EA9E20

inline __m128 Spread_140EAEE90(const float* p)
{
    const __m128 v = _mm_load_ss(p);
    return _mm_shuffle_ps(v, v, 0);
}

struct __declspec(align(32)) Splat_140EAEE90
{
    __m128 aFirst[3];
    __m128 aSecond[3];
};

// Runs the kernel over groups of four floats; an operand with no step is spread over a block of its own.
// 0x0000000140EAEE90
void sub_0000000140EAEE90(int nCount, float* pDest, int nWidth, int nLength, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep)
{
    Splat_140EAEE90 tSplat;
    const float*& pFrom = pFirst;
    if (nWidth == 4)
    {
        if (!nFirstStep)
        {
            const __m128 vValue = Spread_140EAEE90(pFrom);
            tSplat.aFirst[0] = vValue;
            tSplat.aFirst[1] = vValue;
            tSplat.aFirst[2] = vValue;
            pFrom = (const float*)tSplat.aFirst;
        }
        if (!nSecondStep && pSecond)
        {
            const __m128 vValue = Spread_140EAEE90(pSecond);
            tSplat.aSecond[0] = vValue;
            tSplat.aSecond[1] = vValue;
            tSplat.aSecond[2] = vValue;
            pSecond = (const float*)tSplat.aSecond;
        }
        sub_0000000140EA9E20(nCount, pDest, pDest + (unsigned int)nLength, pFrom, nFirstStep ? 48 : 0, pSecond, nSecondStep ? 48 : 0);
    }
}
