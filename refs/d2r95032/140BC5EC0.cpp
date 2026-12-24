extern "C" unsigned long long __cdecl strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

// strlcpy: copies as much of the source as fits, always terminates, returns the source length.
// 0x0000000140BC5EC0
unsigned long long sub_0000000140BC5EC0(char* pDst, unsigned long long nSize, const char* pSrc)
{
    unsigned long long nLength = strlen(pSrc);
    if (nSize)
    {
        --nSize;
        unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(pDst, pSrc, nCopy);
        pDst[nCopy] = 0;
    }
    return nLength;
}
