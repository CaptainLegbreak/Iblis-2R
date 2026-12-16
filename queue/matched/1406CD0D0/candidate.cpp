extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

struct InlineString_1406CD0D0
{
    String_140035890 tString;               // 0x00
    char aInline[0x10];                     // 0x18
};

// Constructs the string as nCount copies of ch.
// 0x00000001406CD0D0
InlineString_1406CD0D0* sub_00000001406CD0D0(InlineString_1406CD0D0* pThis, unsigned long long nCount, char ch)
{
    pThis->tString.nSize = 0;
    pThis->tString.pData = pThis->aInline;
    pThis->tString.nCapacity = 0x800000000000000F;
    pThis->tString.pData[0] = '\0';
    sub_000000014005CEC0(&pThis->tString, nCount);
    if (nCount)
        memset(pThis->tString.pData, ch, nCount);
    pThis->tString.pData[nCount] = '\0';
    pThis->tString.nSize = nCount;
    return pThis;
}
