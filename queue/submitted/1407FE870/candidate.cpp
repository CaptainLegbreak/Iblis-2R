typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i a, __m128i b);
extern "C" int _mm_movemask_epi8(__m128i a);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct Result_14080C0B0
{
    int nCode;                              // 0x00
};

const char* sub_00000001407F4750(const char* pBegin, const char* pEnd, Result_14080C0B0* pResult);   // 0x00000001407F4750
// iblis: differs the parser returns where it stopped (rax), which this caller passes back; the verified caller ignores it

// SSE2 string length: scans aligned 16-byte blocks for the terminator.
inline unsigned int SseStrlen_1407FE870(const char* szText)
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

// Clears the result, finds the end of the text when none is given, then parses [szBegin, szEnd) into a local
// result and copies it out; returns where the parse stopped.
// 0x00000001407FE870
const char* sub_00000001407FE870(Result_14080C0B0* pResult, const char* szBegin, const char* szEnd)
{
    pResult->nCode = 0;
    if (!szEnd)
    {
        unsigned int nLength;
        if (!szBegin)
            nLength = 0;
        else
            nLength = SseStrlen_1407FE870(szBegin);
        szEnd = szBegin + nLength;
    }
    Result_14080C0B0 tResult;
    tResult.nCode = 0;
    const char* pStop = sub_00000001407F4750(szBegin, szEnd, &tResult);
    pResult->nCode = tResult.nCode;
    return pStop;
}
