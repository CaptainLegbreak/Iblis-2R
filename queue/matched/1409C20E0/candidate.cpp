struct Item_00000001409C20E0
{
    char pad0[8];
    void* pValue;
};

struct Range_00000001409C20E0
{
    char pad0[8];
    unsigned int nStart;
    char padC[4];
};

struct Group_00000001409C20E0
{
    Range_00000001409C20E0* pRanges;
    char pad8[8];
    unsigned int nBase;
    char pad14[4];
};

struct Table_00000001409C20E0
{
    char pad0[0x178];
    unsigned long long nDirtyMask;
    char pad140[0x20];
    Group_00000001409C20E0* pGroups;
    char pad168[8];
    void** pSlots;
};

// Copies each item's value into a group's slot range, then marks the group dirty.
// 0x00000001409C20E0
void sub_00000001409C20E0(Table_00000001409C20E0* pThis, unsigned int nGroup, unsigned int nRange, unsigned int nOffset, unsigned int nCount, Item_00000001409C20E0** ppItems)
{
    Group_00000001409C20E0* pGroup = &pThis->pGroups[nGroup];
    void** ppSlots = &pThis->pSlots[pGroup->pRanges[nRange].nStart + pGroup->nBase + nOffset];
    for (unsigned int i = 0; i < nCount; ++i)
        ppSlots[i] = ppItems[i]->pValue;
    pThis->nDirtyMask |= 1ull << nGroup;
}
