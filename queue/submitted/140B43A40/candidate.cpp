extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

// Copies the string (or "{null}") into the buffer, truncating to fit, and returns the full length.
// 0x0000000140B43A40
unsigned long long sub_0000000140B43A40(char* pDest, unsigned long long nSize, const char* pSource)
{
    const char* pText = !pSource ? "{null}" : pSource;
    unsigned long long nLength = strlen(pText);
    if (nSize)
    {
        unsigned long long nCopy = nSize - 1;
        if (nLength < nCopy)
        {
            nCopy = nLength;
        }
        memcpy(pDest, pText, nCopy);
        pDest[nCopy] = '\0';
    }
    return nLength;
}
