extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

struct Capacity_140237810
{
    unsigned long long nCount : 63;
    unsigned long long bLocal : 1;
};

struct InlineString_140237810
{
    String_140035890 tString;               // 0x00
    char aInline[0x40];                     // 0x18
};

struct Text_140237810
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// Constructs a string with a 64-byte local buffer from the text span.
// 0x0000000140237810
InlineString_140237810* sub_0000000140237810(InlineString_140237810* pThis, const Text_140237810* pSource)
{
    pThis->tString.nSize = 0;
    pThis->tString.pData = pThis->aInline;
    pThis->tString.nCapacity = 0x800000000000000F;
    pThis->tString.pData[0] = '\0';
    ((Capacity_140237810*)&pThis->tString.nCapacity)->nCount = 0x3F;
    unsigned long long nLength = pSource->nLength;
    const char* pText = pSource->pText;
    sub_000000014005CEC0(&pThis->tString, nLength);
    if (nLength)
        memcpy(pThis->tString.pData, pText, nLength);
    pThis->tString.pData[nLength] = '\0';
    pThis->tString.nSize = nLength;
    return pThis;
}
