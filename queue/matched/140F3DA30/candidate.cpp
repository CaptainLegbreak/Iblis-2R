#include <emmintrin.h>
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// SSE2 string length: scans aligned 16-byte blocks for the terminator.
inline unsigned int SseStrlen(const char* szText)
{
    const __m128i* pBlock = (const __m128i*)((unsigned long long)szText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)szText & 15;
    unsigned int nMask = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_setzero_si128(), *pBlock)) >> nShift << nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        __m128i vZero = _mm_setzero_si128();
        do
        {
            ++pBlock;
            nMask = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        }
        while (nMask == 0);
        nIndex = !_BitScanForward(&nIndex, nMask) ? 32 : nIndex;
    }
    return (unsigned int)((const char*)pBlock - szText) + nIndex;
}

inline unsigned int TextLength(const char* szText)
{
    if (!szText)
        return 0;
    return SseStrlen(szText);
}

const char* sub_000000014080C030(float* pResult, const char* szBegin, const char* szEnd);   // 0x000000014080C030

struct Vector_140F3DA30
{
    float a[4];
};

// Reads 4 numbers separated by commas from a text; clears them and returns null when it doesn't parse.
// 0x0000000140F3DA30
const char* sub_0000000140F3DA30(Vector_140F3DA30* pResult, void* pUnused, const char* szText)
{
    const char* szEnd = szText + TextLength(szText);
    const char* p = sub_000000014080C030(&pResult->a[0], szText, szEnd);
    if (p)
    {
        for (unsigned int i = 1; i < 4; ++i)
        {
            if (p >= szEnd - 1 || *p != ',')
                goto Failed;
            p = sub_000000014080C030(&pResult->a[i], p + 1, szEnd);
            if (!p)
                goto Failed;
        }
        return p;
    }
Failed:
    pResult->a[0] = 0.0f;
    pResult->a[1] = 0.0f;
    pResult->a[2] = 0.0f;
    pResult->a[3] = 0.0f;
    return nullptr;
}
