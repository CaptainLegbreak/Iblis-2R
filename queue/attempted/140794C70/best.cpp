// Fills nCount 16-byte blocks at pDest with the 16-byte pattern at pPattern, using streaming stores. An unaligned
// destination is first brought to 16-byte alignment one float at a time, rotating the pattern to keep it in step.
#include <xmmintrin.h>

// 0x0000000140794C70
void sub_0000000140794C70(float* pDest, const float* pPattern, unsigned int nCount)
{
    float* pEnd = (float*)((char*)pDest + (nCount << 4));
    if (((unsigned long long)pDest & 0xF) == 0)
    {
        float* pLast = pEnd - 16;
        if (pDest <= pLast)
        {
            __m128 vPattern = _mm_loadu_ps(pPattern);
            do
            {
                _mm_stream_ps(pDest, vPattern);
                _mm_stream_ps(pDest + 4, vPattern);
                _mm_stream_ps(pDest + 8, vPattern);
                _mm_stream_ps(pDest + 12, vPattern);
                pDest += 16;
            } while (pDest <= pLast);
        }
        if (pDest < pEnd)
        {
            __m128 vPattern = _mm_loadu_ps(pPattern);
            do
            {
                _mm_stream_ps(pDest, vPattern);
                pDest += 4;
            } while (pDest < pEnd);
        }
        return;
    }
    if (nCount < 4)
    {
        __m128 vPattern = _mm_loadu_ps(pPattern);
        float f0 = vPattern.m128_f32[0];
        float f1 = vPattern.m128_f32[1];
        float f2 = vPattern.m128_f32[2];
        float f3 = vPattern.m128_f32[3];
        for (; pDest < pEnd; pDest += 4)
        {
            pDest[0] = f0;
            pDest[1] = f1;
            pDest[2] = f2;
            pDest[3] = f3;
        }
        return;
    }
    __m128 vPattern = _mm_loadu_ps(pPattern);
    unsigned int nLead = 4 - (((unsigned long long)pDest >> 2) & 3);
    for (unsigned long long i = nLead; i != 0; --i)
    {
        _mm_store_ss(pDest, vPattern);
        vPattern = _mm_shuffle_ps(vPattern, vPattern, 0x39);
        ++pDest;
    }
    float* pLast = pEnd - 4;
    for (; pDest <= pLast; pDest += 4)
        _mm_stream_ps(pDest, vPattern);
    for (; pDest < pEnd; ++pDest)
    {
        _mm_store_ss(pDest, vPattern);
        vPattern = _mm_shuffle_ps(vPattern, vPattern, 0x39);
    }
}
