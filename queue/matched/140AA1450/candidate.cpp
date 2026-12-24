#include <cstring>

typedef unsigned long long size_t;
#pragma intrinsic(memcpy, strlen)

// Copies the string *ppSource into pBuffer (always terminated, cut to fit) and returns the full source length.
// 0x0000000140AA1450
size_t sub_0000000140AA1450(char* pBuffer, size_t nBufferSize, const char** ppSource)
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
