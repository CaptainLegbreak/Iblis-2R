extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);
};

inline void Copy(char* pTo, const char* pFrom, unsigned long long nLength) { if (nLength) memcpy(pTo, pFrom, nLength); }
inline void Move(char* pTo, const char* pFrom, unsigned long long nLength) { if (nLength) memmove(pTo, pFrom, nLength); }

// Appends the text to the string; the text may lie inside the string's own buffer.
// 0x000000014005EEE0
String_1400357E0& String_1400357E0::append(const char* pText, unsigned long long nLength)
{
    unsigned long long nOffset = pText - pData;
    unsigned long long nNewSize = nSize + nLength;
    reserve(nNewSize);
    char* pBuffer = pData;
    if (nOffset < nSize)
        Move(pBuffer + nSize, pBuffer + nOffset, nLength);
    else
        Copy(pBuffer + nSize, pText, nLength);
    pData[nNewSize] = '\0';
    nSize = nNewSize;
    return *this;
}
