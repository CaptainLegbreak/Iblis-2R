void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014013FF20_Object(void* pTo, const void* pFrom);   // 0x000000014013FF20
// iblis: differs the tree defines it as the move constructor of sub_000000014013FF20_Object; called here as a plain two-pointer function
void sub_0000000140C04D00(void* pTo, const void* pFrom);   // 0x0000000140C04D00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Optional64_140C0DD90
{
    long long nValue;                       // 0x00
    bool bSet;                              // 0x08
};

struct OptionalBlock_140C0DD90
{
    char aValue[0x120];                     // 0x000
    bool bSet;                              // 0x120
};

struct Optional32_140C0DD90
{
    int nValue;                             // 0x00
    bool bSet;                              // 0x04
};

struct Object_140C0DD90
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    char tFirst[0x28];                      // 0x008
    char tSecond[0x30];                     // 0x030
    Optional64_140C0DD90 tCount;            // 0x060
    OptionalBlock_140C0DD90 tBlock;         // 0x070
    char pad0x191[0x198 - 0x191];
    Optional32_140C0DD90 tIndex;            // 0x198
};

// Copy constructor.
// 0x0000000140C0DD90
Object_140C0DD90* sub_0000000140C0DD90(Object_140C0DD90* pThis, const Object_140C0DD90* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    ::String_000000014005D060(pThis->tFirst, pOther->tFirst);
    sub_000000014013FF20_Object(pThis->tSecond, pOther->tSecond);
    pThis->tCount.bSet = pOther->tCount.bSet;
    if (pThis->tCount.bSet)
        pThis->tCount.nValue = pOther->tCount.nValue;
    OptionalBlock_140C0DD90* pBlock = &pThis->tBlock;
    const OptionalBlock_140C0DD90* pOtherBlock = &pOther->tBlock;
    pBlock->bSet = pOtherBlock->bSet;
    if (pBlock->bSet)
        sub_0000000140C04D00(pBlock, pOtherBlock);
    pThis->tIndex.bSet = pOther->tIndex.bSet;
    if (pThis->tIndex.bSet)
        pThis->tIndex.nValue = pOther->tIndex.nValue;
    return pThis;
}
