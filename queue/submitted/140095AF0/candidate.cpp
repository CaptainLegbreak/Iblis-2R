extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// Appends nCount copies of chFill.
// 0x0000000140095AF0
String_140035890* sub_0000000140095AF0(String_140035890* pString, unsigned long long nCount, char chFill)
{
    unsigned long long nNewSize = pString->nSize + nCount;
    sub_000000014005CEC0(pString, nNewSize);
    if (nCount)
        memset(pString->pData + pString->nSize, chFill, nCount);
    pString->pData[nNewSize] = '\0';
    pString->nSize = nNewSize;
    return pString;
}
