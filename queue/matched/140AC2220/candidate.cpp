// 0x0000000140AC2220  lane 2r-djd1
// Formats a bool as text into a fixed buffer: copies as much of the text as fits, always terminates it, and returns
// the text's full length.

#include <cstring>

extern const char* const g_00000001415C0EC0;   // 0x00000001415C0EC0
extern const char* const g_00000001415C0F00;   // 0x00000001415C0F00

// 0x0000000140AC2220
unsigned long long sub_0000000140AC2220(char* pBuffer, unsigned long long nSize, const bool* pValue)
{
    const char* pText = *pValue ? g_00000001415C0EC0 : g_00000001415C0F00;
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
