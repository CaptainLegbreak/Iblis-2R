// 0x00000001407737E0  assigns a C string to a string object (SSE length scan), returns the object

typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    int m128i_i32[4];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i vLeft, __m128i vRight);
extern "C" int _mm_movemask_epi8(__m128i vValue);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

int sub_00000001414E8050(const char* szString1, const char* szString2, unsigned long long nCount);   // 0x00000001414E8050

static inline int StringLength(const char* pText)
{
    if (!pText)
        return 0;
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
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

// Whether the text starts with the prefix (a length of 0 means "measure it"). A missing or empty prefix always
// matches; a missing text never does.
// 0x00000001407A6230
bool sub_00000001407A6230(const char* pText, const char* pPrefix, unsigned int nTextLength, unsigned int nPrefixLength)
{
    if (!pPrefix)
        return true;
    if (!nPrefixLength)
        nPrefixLength = StringLength(pPrefix);
    if (!nPrefixLength)
        return true;
    if (!pText)
        return false;
    if (!nTextLength)
        nTextLength = StringLength(pText);
    if (nTextLength < nPrefixLength)
        return false;
    return sub_00000001414E8050(pPrefix, pText, nPrefixLength) == 0;
}
