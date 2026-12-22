void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140BC60B0
static __declspec(noinline) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001416A9258[pSource[i] >> 4];
            *pOut++ = g_00000001416A9258[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}


struct Key_140B5CCD0
{
    unsigned char aBytes[16];
};
struct Request_140B5CCD0
{
    unsigned long long nOffset;             // 0x00
    unsigned int nSize;                     // 0x08
};
struct Span_140B5CCD0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Range_140B5CCD0
{
    unsigned long long nStart;              // 0x00
    unsigned int nSize;                     // 0x08

    Range_140B5CCD0(unsigned long long n, unsigned int s) : nStart(n), nSize(s) {}
};
struct Storage_140B5CCD0;
int sub_0000000140B66580(Storage_140B5CCD0* pThis, const Key_140B5CCD0* pKey, int nKind, Span_140B5CCD0* pSpan);   // 0x0000000140B66580
// iblis: differs this unit's own types for the same values
int sub_0000000140B66AD0(Storage_140B5CCD0* pThis, const Key_140B5CCD0* pKey, unsigned long long nStart, Range_140B5CCD0* pRange, bool bFlag);   // 0x0000000140B66AD0
// iblis: differs this unit's own types for the same values

template <int N> inline void ToHex(char (&sz)[N], const Key_140B5CCD0* pKey) { sub_0000000140BC60B0(sz, 0x21, pKey->aBytes, 16); }

// After a short read: logs it and trims what is noted of the key to what was read.
// 0x0000000140B5CCD0
void sub_0000000140B5CCD0(Storage_140B5CCD0* pStore, const Key_140B5CCD0* pKey, const Request_140B5CCD0& tRequest, unsigned int nRead)
{
    char szKey[0x28];
    ToHex(szKey, pKey);
    sub_0000000140BD1C10("casc", 4, "<>", 0, "Truncated read for key '%s'. Requested: %u Read: %u.", szKey, tRequest.nSize, nRead);
    Span_140B5CCD0 tSpan;
    if (sub_0000000140B66580(pStore, pKey, 0, &tSpan))
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to get allocated span after truncated read.");
    }
    else
    {
        const unsigned long long nStart = tRequest.nOffset + nRead;
        Range_140B5CCD0 tRange(nStart, tSpan.nSize - (unsigned int)nStart);
        if (sub_0000000140B66AD0(pStore, pKey, nStart, &tRange, false))
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to update residency after truncated read.");
    }
}
