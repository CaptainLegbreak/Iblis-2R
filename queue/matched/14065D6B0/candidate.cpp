
#include <cstring>

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct InlineString_14065D6B0
{
    String_1400357E0 tString;               // 0x00
    char aInline[0x10];                     // 0x18
};

// Constructs the string as nCount copies of ch.
// 0x000000014065D6B0
InlineString_14065D6B0* sub_000000014065D6B0(InlineString_14065D6B0* pThis, unsigned long long nCount, char ch)
{
    pThis->tString.nSize = 0;
    pThis->tString.pData = pThis->aInline;
    pThis->tString.nCapacity = 0x800000000000000F;
    pThis->tString.pData[0] = '\0';
    (&pThis->tString)->reserve(nCount);
    if (nCount)
        memset(pThis->tString.pData, ch, nCount);
    pThis->tString.pData[nCount] = '\0';
    pThis->tString.nSize = nCount;
    return pThis;
}
