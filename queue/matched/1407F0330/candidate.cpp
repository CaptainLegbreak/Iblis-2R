// Removes a path's extension in place (the length is taken again when the first count is zero, as retail does): the text from the last '.' after the last '/' or '\', unless that dot is the
// last character or sits at the position g_0000000141D38140 holds.
#include <emmintrin.h>
#include <intrin.h>

extern int g_0000000141D38140;   // 0x0000000141D38140

static inline int StringLength(const char* pText)
{
    if (!pText)
        return 0;
    __m128i vZero = _mm_setzero_si128();
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> nShift) << nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        unsigned long nLast;
        if (!_BitScanForward(&nLast, nMask))
            nLast = 32;
        nIndex = nLast;
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}

// 0x00000001407F0330
void sub_00000001407F0330(char* pPath)
{
    if (!pPath)
        return;
    unsigned int nLength = StringLength(pPath);
    if (!nLength)
        nLength = StringLength(pPath);
    for (unsigned int i = nLength; i; )
    {
        --i;
        char c = pPath[i];
        if (c == '.')
        {
            if (i != nLength - 1 && i != g_0000000141D38140)
                pPath[i] = 0;
            return;
        }
        if (c == '/' || c == '\\')
            return;
    }
}
