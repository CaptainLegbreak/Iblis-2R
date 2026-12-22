extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

// The length of a string held in a buffer of nMax bytes.
inline unsigned long long BoundedLength_1402330C0(const char* szText, unsigned long long nMax)
{
    const char* pText = szText;
    const char* pEnd = szText + nMax;
    while (pText < pEnd && *pText)
        ++pText;
    return pText - szText;
}

// Appends szSource to the string in szDest, both buffers of 256 bytes, always terminating it; returns the length the
// result would have had with room enough (strlcat).
// 0x00000001402330C0
unsigned long long sub_00000001402330C0(char* szDest, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = 256 > nDestLength ? 256 - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    struct { unsigned long long v; } tLength;
    tLength.v = BoundedLength_1402330C0(szSource, 256);
    if (nRoom)
    {
        unsigned long long nLimit = nRoom - 1;
        unsigned long long nCopy = tLength.v < nLimit ? tLength.v : nLimit;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return tLength.v + nDestLength;
}
