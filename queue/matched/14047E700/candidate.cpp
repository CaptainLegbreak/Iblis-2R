// Constructs a string from a pointer and length: starts empty in the inline buffer, reserves the length, copies
// the characters and terminates them.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14047E700
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEA0(String_14047E700* pString, unsigned long long nCapacity);   // 0x000000014005CEA0
// iblis: differs the string type is named for this unit; layout and call are the same

struct StringView_14047E700
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x000000014047E700
String_14047E700* sub_000000014047E700(String_14047E700* pString, const StringView_14047E700* pSource)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0xF;
    pString->bNotOwned = 1;
    pString->aBuffer[0] = '\0';
    const unsigned long long nSize = pSource->nSize;
    const char* pData = pSource->pData;
    pString->nCapacity = 0x3FF;
    pString->bNotOwned = 1;
    sub_000000014005CEA0(pString, nSize);
    if (nSize)
        memcpy(pString->pData, pData, nSize);
    pString->pData[nSize] = '\0';
    pString->nSize = nSize;
    return pString;
}
