extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

// Constructs a string from a C string: starts empty in the inline buffer, marks a 64-byte inline capacity,
// reserves the length, copies the characters and terminates them.
// 0x00000001404D4970
String_140035890* sub_00000001404D4970(String_140035890* pString, const char* pText)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0xF;
    pString->bNotOwned = 1;
    pString->aBuffer[0] = '\0';
    const unsigned long long nSize = *pText ? strlen(pText) : 0;
    pString->nCapacity = 0x7F;
    pString->bNotOwned = 1;
    sub_000000014005CEC0(pString, nSize);
    if (nSize)
        memcpy(pString->pData, pText, nSize);
    pString->pData[nSize] = '\0';
    pString->nSize = nSize;
    return pString;
}
