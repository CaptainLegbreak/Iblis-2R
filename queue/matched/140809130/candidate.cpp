// Writes a value as text: a single value as the callback formats it, or several as "name<count>(a, b, c)", then
// sends the line to the owner's writer. False when the line would not fit.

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

struct Writer_140817440;
struct Writer_140817440_VTable
{
    void* aSlots[9];                        // 0x00
    unsigned long long (*Write)(Writer_140817440* pThis, const void* pData, unsigned long long nSize);   // 0x48
};
struct Writer_140817440
{
    Writer_140817440_VTable* vtbl;          // 0x00
};

struct Owner_140809130
{
    void* p00;                              // 0x00
    Writer_140817440* pWriter;              // 0x08
};

typedef unsigned int (*Format_140809130)(Owner_140809130* pOwner, char* pOut, unsigned int nSpace, void* pContext, const char* pValue);

unsigned int sub_000000014080B450(char* pBuffer, const char* szFormat, ...);   // 0x000000014080B450
// iblis: differs the line is a plain 0x80-byte char array here, the same storage its ShortText wraps

// What follows each component: ")" after the last one, ", " between them.
extern const char g_0000000141756F70[];   // 0x0000000141756F70

// 0x0000000140809130
bool sub_0000000140809130(Owner_140809130* pOwner, const char* pValues, unsigned int nStride, const char* szType,
    void* pContext, unsigned int nCount, Format_140809130 pfnFormat)
{
    char szLine[0x80];
    unsigned int nLength = 0;
    bool bSingle = false;
    if (nCount != 1)
        nLength = sub_000000014080B450(szLine, "%s%d(", szType, nCount);
    else
        bSingle = true;
    unsigned int nLast;
    do
    {
        --nCount;
        nLength += pfnFormat(pOwner, szLine + nLength, 0x80 - nLength, pContext, pValues);
        pValues += nStride;
        if (nLength >= 0x7D)
            return false;
        nLast = nLength;
        szLine[nLength] = g_0000000141756F70[nCount * 2];
        szLine[nLength + 1] = g_0000000141756F70[nCount * 2 + 1];
        nLength += 2;
    } while (nCount);
    if (bSingle)
        szLine[nLast] = 0;
    Writer_140817440* pWriter = pOwner->pWriter;
    unsigned long long (*pfnWrite)(Writer_140817440*, const void*, unsigned long long) = pWriter->vtbl->Write;
    pfnWrite(pWriter, szLine, (unsigned int)StringLength(szLine));
    return true;
}
