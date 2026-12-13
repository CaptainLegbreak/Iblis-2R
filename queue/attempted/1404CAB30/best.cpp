extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is inline
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

struct View_1404CAB30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct InlineString_1404CAB30
{
    String_140035890 tString;               // 0x00
    char aBuffer[0x400];                    // 0x18
};

// Constructs a string with 1 KB of inline storage from a view.
// 0x00000001404CAB30
InlineString_1404CAB30* sub_00000001404CAB30(InlineString_1404CAB30* pThis, const View_1404CAB30* pView)
{
    pThis->tString.nSize = 0;
    pThis->tString.pData = pThis->aBuffer;
    pThis->tString.nCapacity = 0x800000000000000Full;
    pThis->tString.pData[0] = 0;
    pThis->tString.nCapacity |= 0x3FF;
    const char* pSource = pView->pData;
    unsigned long long nSize = pView->nSize;
    sub_000000014005CEC0(&pThis->tString, nSize);
    if (nSize)
        memcpy(pThis->tString.pData, pSource, nSize);
    pThis->tString.pData[nSize] = 0;
    pThis->tString.nSize = nSize;
    return pThis;
}
