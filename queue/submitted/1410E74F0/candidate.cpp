#include <cstring>

struct String_140035890
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0

// A four-character code, kept as its bytes in reverse order.
struct FourCC_1410E74F0
{
    unsigned char aBytes[4];

    String_140035890 ToString() const;
};

// Writes the code's characters to pOut, most significant first and without zero bytes, and terminates them.
inline int WriteFourCC_1410E74F0(const unsigned char* pBytes, char* pOut)
{
    int n = 0;
    for (int i = 3; i >= 0; --i)
    {
        if (pBytes[i])
            pOut[n++] = pBytes[i];
    }
    pOut[n] = 0;
    return n;
}

// The code as text, most significant byte first, leaving out zero bytes.
// 0x00000001410E74F0
String_140035890 FourCC_1410E74F0::ToString() const
{
    char szText[5];
    WriteFourCC_1410E74F0(aBytes, szText);

    String_140035890 sText;
    sub_000000014005CDA0(&sText, szText, *szText ? strlen(szText) : 0);
    return sText;
}
