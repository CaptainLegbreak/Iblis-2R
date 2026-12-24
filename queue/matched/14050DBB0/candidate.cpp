extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct String_14050DBB0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[20];               // 0x18
};

void sub_000000014005CEA0(String_14050DBB0* pString, unsigned long long nLength);   // 0x000000014005CEA0
// iblis: differs this string type has a 20-byte local buffer, so the reserve call takes it by its own type

// 0x000000014050DBB0
String_14050DBB0* sub_000000014050DBB0(String_14050DBB0* pString, const char* pText)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    pString->nCapacity = 0x8000000000000013;
    sub_000000014005CEA0(pString, nLength);
    if (nLength != 0)
    {
        memcpy(pString->pData, pText, nLength);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
    return pString;
}
