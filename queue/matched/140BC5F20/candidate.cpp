extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

// Appends szSource to the string in szDest, a buffer of nSize bytes, always terminating it; returns the length the
// result would have had with room enough (strlcat).
// 0x0000000140BC5F20
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    struct { unsigned long long v; } nSourceLengthHeld;   // non-original: a one-member struct decides the register
    nSourceLengthHeld.v = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = nSourceLengthHeld.v < nRoom - 1 ? nSourceLengthHeld.v : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return nSourceLengthHeld.v + nDestLength;
}
