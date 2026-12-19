extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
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

struct StringView_0000000140C02510
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// Builds a string from a view: starts empty on the inline buffer, then copies the view's characters.
// 0x0000000140C02510
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0xF;
    pString->bNotOwned = 1;
    pString->pData[0] = '\0';
    const unsigned long long nSize = pView->nSize;
    const char* pData = pView->pData;
    pString->nCapacity = 0x31;
    pString->bNotOwned = 1;
    sub_000000014005CEC0(pString, nSize);
    if (nSize)
        memcpy(pString->pData, pData, nSize);
    pString->pData[nSize] = '\0';
    pString->nSize = nSize;
    return pString;
}
