typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i a, __m128i b);
extern "C" int _mm_movemask_epi8(__m128i a);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// SSE2 string length: scans aligned 16-byte blocks for the terminator.
inline unsigned int SseStrlen_1407FC350(const char* szText)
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

struct StringView_1407FC350
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08
};

// Points the view at the text and measures it; a null text gives an empty view.
inline StringView_1407FC350* Impl_1407FC350(StringView_1407FC350* pView, const char* szText)
{
    if (!szText)
    {
        pView->pText = szText;
        pView->nLength = 0;
        return pView;
    }
    int nLength = (int)SseStrlen_1407FC350(szText);
    pView->pText = szText;
    pView->nLength = nLength;
    return pView;
}

// 0x00000001407FC350
StringView_1407FC350* sub_00000001407FC350(StringView_1407FC350* pView, const char* szText)
{
    return Impl_1407FC350(pView, szText);
}
