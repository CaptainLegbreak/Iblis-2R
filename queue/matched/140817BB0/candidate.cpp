typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i a, __m128i b);
extern "C" int _mm_movemask_epi8(__m128i a);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)
int sub_000000014157A8FC(const char* szString1, const char* szString2, unsigned long long nCount);   // 0x000000014157A8FC

const char* sub_00000001407F4750(const char* pText, const char* pEnd, int* pValue);   // 0x00000001407F4750
void sub_0000000140806260(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806260

// SSE2 string length: scans aligned 16-byte blocks for the terminator.
inline unsigned int SseStrlen_140817BB0(const char* szText)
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

// Reads a bool from the first nLength characters: "false", "true", or a number 0 or 1 followed by ')'.
// Returns how many characters it used; 0 when there is no number and ')'; another number is reported and sets true.
// 0x0000000140817BB0
int sub_0000000140817BB0(const char* szText, unsigned int nLength, bool* pValue, unsigned int* pFlags)
{
    if (nLength >= 5 && !sub_000000014157A8FC(szText, "false", 5))
    {
        *pValue = false;
        return 5;
    }
    if (nLength >= 4 && !sub_000000014157A8FC(szText, "true", 4))
    {
        *pValue = true;
        return 4;
    }
    const char* szEnd = szText + nLength;
    if (!szEnd)
    {
        unsigned int nTextLength;
        if (!szText)
            nTextLength = 0;
        else
            nTextLength = SseStrlen_140817BB0(szText);
        szEnd = szText + nTextLength;
    }
    int nValue = 0;
    const char* pStop = sub_00000001407F4750(szText, szEnd, &nValue);
    if (!pStop || *pStop != ')')
        return 0;
    if (nValue == 0)
    {
        *pValue = nValue != 0;
        return (int)(pStop - szText) + 1;
    }
    if (nValue == 1)
    {
        *pValue = nValue != 0;
        return (int)(pStop - szText) + 1;
    }
    sub_0000000140806260(pFlags, (void*)"unexpected expression: \"%s\", expecting [bool]", szText);
    *pValue = true;
    return 0;
}
