extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bLocal : 1;       //       pData is the local buffer
    char aBuffer[16];               // 0x18
};


// Constructs the string from a C string.
// 0x14007E230
String_1400357E0* sub_000000014007E230(String_1400357E0* pString, const char* pText)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 15;
    pString->bLocal = 1;
    pString->pData[0] = 0;
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    pString->nCapacity = 0xFF;
    pString->reserve(nLength);
    if (nLength != 0)
        memcpy(pString->pData, pText, nLength);
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
    return pString;
}
