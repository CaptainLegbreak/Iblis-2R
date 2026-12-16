// Appends a string to a 256-byte buffer the way strlcat does: copies what fits, keeps the buffer terminated, and
// returns the length the joined string would have had.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

inline unsigned long long StrNLen_1402330C0(const char* szText, unsigned long long nMax)
{
    const char* pEnd = szText + nMax;
    const char* p = szText;
    while (p < pEnd && *p)
        ++p;
    return p - szText;
}

template <class T>
inline const T& Min_1402330C0(const T& a, const T& b)
{
    return b < a ? b : a;
}

inline unsigned long long StrLCat_1402330C0(char* szDest, const char* szSrc, unsigned long long nSize)
{
    unsigned long long nDestLength = strlen(szDest);
    char* pEnd = szDest + nDestLength;
    unsigned long long nRoom = nDestLength < nSize ? nSize - nDestLength : 0;
    unsigned long long nSrcLength = StrNLen_1402330C0(szSrc, nSize);
    if (nRoom)
    {
        const unsigned long long nCopy = Min_1402330C0(nRoom - 1, nSrcLength);
        memcpy(pEnd, szSrc, nCopy);
        pEnd[nCopy] = 0;
    }
    return nSrcLength + nDestLength;
}

// 0x00000001402330C0
unsigned long long sub_00000001402330C0(char* szDest, const char* szSrc)
{
    return StrLCat_1402330C0(szDest, szSrc, 0x100);
}
