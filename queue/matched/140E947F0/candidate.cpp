#include <emmintrin.h>
struct Offsets_140E94C90
{
    unsigned int a[12];
};
struct Source_140E94C90
{
    unsigned int n0;
    unsigned int nValue;            // 0x04
};
// Copies the values, four at a time past the cache when the target is aligned. The first argument is never read.
// 0x0000000140E947F0
void sub_0000000140E947F0(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount)
{
    unsigned int* pEnd = pOut + nCount;
    if (((unsigned long long)pOut & 0xF) == 0)
    {
        // non-original: the two empty loops keep the end pointer's step back and its step forward apart, as the image has them
        for (int nOnce = 1; nOnce < 2; ++nOnce) {}
        pEnd -= 4;
        while (pOut <= pEnd)
        {
            const __m128 a = _mm_loadu_ps((const float*)pSource);
            const __m128 b = _mm_loadu_ps((const float*)(pSource + 2));
            pSource += 4;
            _mm_stream_ps((float*)pOut, _mm_shuffle_ps(_mm_shuffle_ps(a, a, 0xDD), _mm_shuffle_ps(b, b, 0xDD), 0xE4));
            pOut += 4;
        }
        pEnd += 4;
        _mm_sfence();
        for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    }
    while (pOut < pEnd)
    {
        *pOut++ = pSource->nValue;
        ++pSource;
    }
}
