// The current index of the object's reader (+0x148): base + position while the position is within the limit, else
// the reader's own fallback function (its function table at +0x38, entry +0x40).

struct sub_0000000140A7A9B0_Reader;

struct sub_0000000140A7A9B0_Functions
{
    char _unk0x00[0x40];
    int (*pfnFallback)(sub_0000000140A7A9B0_Reader* pReader);   // +0x40
};

struct sub_0000000140A7A9B0_Reader
{
    char _unk0x00[0x1C];
    int nLimit;                                      // +0x1C
    int nBase;                                       // +0x20
    char _unk0x24[0x04];
    int nPosition;                                   // +0x28
    char _unk0x2C[0x0C];
    sub_0000000140A7A9B0_Functions* pFunctions;      // +0x38
};

struct sub_0000000140A7A9B0_Object
{
    char _unk0x00[0x148];
    sub_0000000140A7A9B0_Reader* pReader;            // +0x148
};

// 0x0000000140A7A9B0
int sub_0000000140A7A9B0(sub_0000000140A7A9B0_Object* pObject)
{
    sub_0000000140A7A9B0_Reader* pReader = pObject->pReader;
    if (pReader->nPosition <= pReader->nLimit)
        return pReader->nBase + pReader->nPosition;
    auto pfnFallback = pReader->pFunctions->pfnFallback;
    return pfnFallback(pReader);
}
