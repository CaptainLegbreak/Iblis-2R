extern "C" unsigned long long __cdecl strlen(const char* pString);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
unsigned long long sub_00000001415801E4(const char* pString, unsigned long long nMaximum);   // 0x00000001415801E4

// Appends the text to the buffer, truncating so the result fits the buffer size with its terminator; returns the length the full result would have had.
// 0x0000000140238060
unsigned long long sub_0000000140238060(char* pBuffer, const char* pText, unsigned long long nSize)
{
    unsigned long long nLength = sub_00000001415801E4(pBuffer, nSize);
    if (nLength == nSize)
        return nLength;
    unsigned long long nTotal = strlen(pText) + nLength;
    unsigned long long nEnd = nTotal < nSize - 1 ? nTotal : nSize - 1;
    memcpy(pBuffer + nLength, pText, nEnd - nLength);
    pBuffer[nEnd] = 0;
    return nTotal;
}
