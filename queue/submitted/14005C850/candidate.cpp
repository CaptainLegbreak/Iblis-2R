extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// 0x000000014005C850
unsigned long long sub_000000014005C850(char* szDest, const char* szSource, unsigned long long nDestSize)
{
    unsigned long long nLength = strlen(szSource);
    if (nDestSize)
    {
        unsigned long long nCopy = nLength < nDestSize - 1 ? nLength : nDestSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}
