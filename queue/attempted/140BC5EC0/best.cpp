// strlcpy: copies as much of the source as fits, always terminates, returns the source length.
extern "C" unsigned long long __cdecl strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

// 0x0000000140BC5EC0
unsigned long long sub_0000000140BC5EC0(char* pDst, unsigned long long nSize, const char* pSrc)
// x
{
    unsigned long long nLength = strlen(pSrc);
    if (nSize)
    {
        --nSize;
        if (nLength < nSize)
            nSize = nLength;
        memcpy(pDst, pSrc, nSize);
        nSize[pDst] = 0;
    }
    return nLength;
}
