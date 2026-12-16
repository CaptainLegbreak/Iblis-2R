typedef unsigned long long size_t;
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);
extern "C" size_t __cdecl strlen(const char* pString);
#pragma intrinsic(memcpy, strlen)

// Copies the string *ppSource into pBuffer (always terminated, cut to fit) and returns the full source length.
// 0x0000000140B1B320
size_t sub_0000000140B1B320(char* pBuffer, size_t nBufferSize, const char** ppSource)
{
    const char* pSource = *ppSource;
    if (!pSource)
    {
        if (nBufferSize)
            *pBuffer = 0;
        return 0;
    }
    size_t nLength = strlen(pSource);
    if (nBufferSize)
    {
        size_t nCopy = nBufferSize - 1;
        if (nLength < nCopy)
            nCopy = nLength;
        memcpy(pBuffer, pSource, nCopy);
        pBuffer[nCopy] = 0;
    }
    return nLength;
}
