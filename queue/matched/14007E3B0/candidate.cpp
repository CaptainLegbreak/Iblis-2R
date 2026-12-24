// Constructs a string from a pointer and length: starts empty in the inline buffer, reserves the length, copies
// the characters and terminates them.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct StringView_14007E3B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x000000014007E3B0
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0xF;
    pString->bNotOwned = 1;
    pString->aBuffer[0] = '\0';
    const unsigned long long nSize = pSource->nSize;
    const char* pData = pSource->pData;
    pString->nCapacity = 0xFF;
    pString->bNotOwned = 1;
    pString->reserve(nSize);
    if (nSize)
        memcpy(pString->pData, pData, nSize);
    pString->pData[nSize] = '\0';
    pString->nSize = nSize;
    return pString;
}
