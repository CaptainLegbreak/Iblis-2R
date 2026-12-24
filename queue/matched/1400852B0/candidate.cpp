extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};


// Appends nCount copies of chFill.
// 0x00000001400852B0
String_1400357E0* sub_00000001400852B0(String_1400357E0* pString, unsigned long long nCount, char chFill)
{
    unsigned long long nNewSize = pString->nSize + nCount;
    pString->reserve(nNewSize);
    if (nCount)
        memset(pString->pData + pString->nSize, chFill, nCount);
    pString->pData[nNewSize] = '\0';
    pString->nSize = nNewSize;
    return pString;
}
