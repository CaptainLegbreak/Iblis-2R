#include <xmmintrin.h>
void sub_0000000140E25B50(int nCount, float* pDest, const float* pEnd, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep);   // 0x0000000140E25B50

struct __declspec(align(32)) Splat_140E2AD70
{
    __m128 aFirst[3];
    __m128 aSecond[3];
};

// Runs the kernel over groups of four triples of floats; an operand with no step is spread over a block of its own.
// 0x0000000140E2AD70
void sub_0000000140E2AD70(int nCount, float* pDest, int nWidth, int nLength, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep)
{
    Splat_140E2AD70 tSplat;
    const float*& pFrom = pFirst;
    if (nWidth == 12)
    {
        if (!nFirstStep)
        {
            const __m128 vValue = _mm_loadu_ps(pFrom); 
            __m128 aRows[3];
           aRows[0] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(0, 2, 1, 0));
            aRows[1] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(1, 0, 2, 1));
            aRows[2] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(2, 1, 0, 2));
            tSplat.aFirst[0] =aRows[0];
            tSplat.aFirst[1] =aRows[1];
            tSplat.aFirst[2] =aRows[2]; 
            pFrom = (const float*)tSplat.aFirst;
        }
        if (!nSecondStep && pSecond)
        {
            const __m128 vValue = _mm_loadu_ps(pSecond);
            tSplat.aSecond[0] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(0, 2, 1, 0));
            tSplat.aSecond[1] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(1, 0, 2, 1));
            tSplat.aSecond[2] = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(2, 1, 0, 2));
            pSecond = (const float*)tSplat.aSecond;
        }
        sub_0000000140E25B50(nCount, pDest, pDest + (unsigned int)(nLength * 3), pFrom, nFirstStep ? 48 : 0, pSecond, nSecondStep ? 48 : 0);
    }
}
