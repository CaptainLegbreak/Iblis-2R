void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014011AB00_Object(void* pTo, const void* pFrom);   // 0x000000014011AB00
// iblis: differs the tree defines it as the move constructor of sub_000000014011AB00_Object; called here as a plain two-pointer function
void sub_0000000140B8A690(void* pTo, const void* pFrom);   // 0x0000000140B8A690
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Optional64_140B930C0
{
    long long nValue;                       // 0x00
    bool bSet;                              // 0x08
};

struct OptionalBlock_140B930C0
{
    char aValue[0x100];                     // 0x000
    bool bSet;                              // 0x120
};

struct Optional32_140B930C0
{
    int nValue;                             // 0x00
    bool bSet;                              // 0x04
};

struct Object_140B930C0
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    char tFirst[0x28];                      // 0x008
    char tSecond[0x30];                     // 0x030
    Optional64_140B930C0 tCount;            // 0x060
    OptionalBlock_140B930C0 tBlock;         // 0x070
    char pad0x191[0x198 - 0x191];
    Optional32_140B930C0 tIndex;            // 0x198
};

// Copy constructor.
// 0x0000000140B930C0
Object_140B930C0* sub_0000000140B930C0(Object_140B930C0* pThis, const Object_140B930C0* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    ::String_000000014005D040(pThis->tFirst, pOther->tFirst);
    sub_000000014011AB00_Object(pThis->tSecond, pOther->tSecond);
    pThis->tCount.bSet = pOther->tCount.bSet;
    if (pThis->tCount.bSet)
        pThis->tCount.nValue = pOther->tCount.nValue;
    OptionalBlock_140B930C0* pBlock = &pThis->tBlock;
    const OptionalBlock_140B930C0* pOtherBlock = &pOther->tBlock;
    pBlock->bSet = pOtherBlock->bSet;
    if (pBlock->bSet)
        sub_0000000140B8A690(pBlock, pOtherBlock);
    pThis->tIndex.bSet = pOther->tIndex.bSet;
    if (pThis->tIndex.bSet)
        pThis->tIndex.nValue = pOther->tIndex.nValue;
    return pThis;
}
