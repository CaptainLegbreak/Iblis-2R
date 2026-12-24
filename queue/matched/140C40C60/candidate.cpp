#include <cstring>

#pragma intrinsic(memcpy, strlen)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with a 0x27-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140C40C60
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x28];             // 0x18

    String_140C40C60(const char* pText);
};

// Builds the string from a terminated text.
// 0x0000000140C40C60
String_140C40C60::String_140C40C60(const char* pText)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x800000000000000FULL;
    *pData = 0;
    unsigned long long nLength = 0;
    if (*pText)
    {
        nLength = strlen(pText);
        nCapacity = 0x8000000000000027ULL;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
    }
    else
    {
        nCapacity = 0x8000000000000027ULL;
        ((String_1400357E0*)this)->reserve(0);
    }
    pData[nLength] = 0;
    nSize = nLength;
}
