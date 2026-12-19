extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 0x30B-character buffer of its own; the capacity's top bit marks that buffer.
struct String_14005ED30
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x30C];             // 0x18

    String_14005ED30(const char* pText);
};

// Builds the string from a terminated text.
// 0x000000014005ED30
String_14005ED30::String_14005ED30(const char* pText)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x800000000000000FULL;
    *pData = 0;
    unsigned long long nLength = 0;
    if (*pText)
    {
        nLength = strlen(pText);
        nCapacity = 0x800000000000030BULL;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
    }
    else
    {
        nCapacity = 0x800000000000030BULL;
        sub_000000014005CEC0((String_14005CEC0*)this, 0);
    }
    pData[nLength] = 0;
    nSize = nLength;
}
