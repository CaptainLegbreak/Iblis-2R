extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEC0
    String_140035890& assign(const char* pText, unsigned long long nLength);
};

inline void Copy(char* pTo, const char* pFrom, unsigned long long nLength) { if (nLength) memcpy(pTo, pFrom, nLength); }
inline void Move(char* pTo, const char* pFrom, unsigned long long nLength) { if (nLength) memmove(pTo, pFrom, nLength); }

// Replaces the string's text with nLength characters from pText, which may lie inside the string's own buffer.
// 0x0000000140069E00
String_140035890& String_140035890::assign(const char* pText, unsigned long long nLength)
{
    unsigned long long nOffset = pText - pData;
    reserve(nLength);
    char* pBuffer = pData;
    if (nOffset < nSize)
        Move(pBuffer, pBuffer + nOffset, nLength);
    else
        Copy(pBuffer, pText, nLength);
    pData[nLength] = '\0';
    nSize = nLength;
    return *this;
}
