extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// Replaces at most one character at nPos with the character c (appending it at the end), keeping the string
// terminated; the two counts were folded to 1 by the linker.
// 0x0000000140B24020
String_140035890* sub_0000000140B24020(String_140035890* pString, unsigned long long nPos, unsigned long long nUnused3,
                                       unsigned long long nUnused4, char c)
{
    unsigned long long nSize = pString->nSize;
    unsigned long long nRemove = nSize - nPos;
    if (nRemove > 1)
        nRemove = 1;
    unsigned long long nNewSize = nSize - nRemove + 1;
    sub_000000014005CEC0(pString, nNewSize);
    char* pAt = pString->pData + nPos;
    unsigned long long nMove = pString->nSize - nRemove - nPos;
    if (nMove)
        memcpy(pAt + 1, pAt + nRemove, nMove);
    memset(pString->pData + nPos, c, 1);
    pString->pData[nNewSize] = '\0';
    pString->nSize = nNewSize;
    return pString;
}
