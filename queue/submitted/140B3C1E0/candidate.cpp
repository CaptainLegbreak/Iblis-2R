// 0x0000000140B3C1E0  lane 2r-djd1
// Formats a bool as text into a fixed buffer: copies as much of the text as fits, always terminates it, and returns
// the text's full length.
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

extern const char* const g_00000001416A6E30;   // 0x00000001416A6E30
extern const char* const g_00000001416A6E70;   // 0x00000001416A6E70

// 0x0000000140B3C1E0
unsigned long long sub_0000000140B3C1E0(char* pBuffer, unsigned long long nSize, const bool* pValue)
{
    const char* pText = *pValue ? g_00000001416A6E30 : g_00000001416A6E70;
    unsigned long long nLength = strlen(pText);
    if (nSize)
    {
        unsigned long long nCopy = nSize - 1;
        if (nLength < nCopy)
            nCopy = nLength;
        memcpy(pBuffer, pText, nCopy);
        pBuffer[nCopy] = 0;
    }
    return nLength;
}
