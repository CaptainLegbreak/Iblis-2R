#include <cstring>

unsigned long long sub_00000001414F1B28(const char* pString, unsigned long long nMaximum);   // 0x00000001414F1B28

// Appends the text to the buffer, truncating so the result fits the buffer size with its terminator; returns the length the full result would have had.
// 0x00000001401F33B0
unsigned long long sub_00000001401F33B0(char* pBuffer, const char* pText, unsigned long long nSize)
{
    unsigned long long nLength = sub_00000001414F1B28(pBuffer, nSize);
    if (nLength == nSize)
        return nLength;
    unsigned long long nTotal = strlen(pText) + nLength;
    unsigned long long nEnd = nTotal < nSize - 1 ? nTotal : nSize - 1;
    memcpy(pBuffer + nLength, pText, nEnd - nLength);
    pBuffer[nEnd] = 0;
    return nTotal;
}
