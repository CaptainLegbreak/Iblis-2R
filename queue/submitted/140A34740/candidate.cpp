struct Item_0000000140A34740
{
    char pad0[0x10];
    void* pValue;
};

struct Range_0000000140A34740
{
    char pad0[8];
    unsigned int nStart;
    char padC[4];
};

struct Group_0000000140A34740
{
    Range_0000000140A34740* pRanges;
    char pad8[8];
    unsigned int nBase;
    char pad14[4];
};

struct Table_0000000140A34740
{
    char pad0[0x100];
    unsigned long long nDirtyMask;
    char pad108[0x20];
    Group_0000000140A34740* pGroups;
    char pad130[0x8];
    void** pSlots;
};

// Copies each item's value into a group's slot range, then marks the group dirty.
// 0x0000000140A34740
void sub_0000000140A34740(Table_0000000140A34740* pThis, unsigned int nGroup, unsigned int nRange, unsigned int nOffset, unsigned int nCount, Item_0000000140A34740** ppItems)
{
    Group_0000000140A34740* pGroup = &pThis->pGroups[nGroup];
    void** ppSlots = &pThis->pSlots[pGroup->pRanges[nRange].nStart + pGroup->nBase + nOffset];
    for (unsigned int i = 0; i < nCount; ++i)
        ppSlots[i] = ppItems[i]->pValue;
    pThis->nDirtyMask |= 1ull << nGroup;
}
