extern int g_0000000141D38140;   // 0x0000000141D38140

struct Item_140EE3940
{
    int n00;                            // 0x00
    unsigned int nWeight;               // 0x04
    char pad08[0x54];
    int nIndex;                         // 0x5C
};

struct ItemSpan_140EE3940
{
    Item_140EE3940** ppItems;           // 0x00
    unsigned int nCount;                // 0x08
    unsigned int pad0C;
};

struct Picker_140EE3940
{
    char pad00[0x08];
    int n08;                            // 0x08
    char pad0C[0x14];
    int n20;                            // 0x20
    char pad24[0x14];
    ItemSpan_140EE3940 tItems;          // 0x38
    unsigned int nTotalWeight;          // 0x48
    char pad4C[0x0C];
    int n58;                            // 0x58
    char pad5C[0x04];
    bool bAnyIndexed;                   // 0x60
    char pad61[0x0F];
    int n70;                            // 0x70
    char pad74[0x14];
    int n88;                            // 0x88

    void Reset()
    {
        tItems.ppItems = nullptr;
        tItems.nCount = 0;
        nTotalWeight = 0;
        bAnyIndexed = false;
        n58 = 0;
        n70 = 0;
        n08 = 0;
        n20 = 0;
    }
};

void sub_0000000140EE45E0(Picker_140EE3940* pThis, bool bFull);   // 0x0000000140EE45E0
bool sub_0000000140EE3A20(Picker_140EE3940* pThis);   // 0x0000000140EE3A20

// Takes a new set of items: totals their weights and notes whether any has an index, then prepares the picker;
// true when it is ready and the total weight is positive.
// 0x0000000140EE3940
bool sub_0000000140EE3940(Picker_140EE3940* pThis, const ItemSpan_140EE3940* pItems)
{
    if (!pThis->n88)
        sub_0000000140EE45E0(pThis, true);
    else
        pThis->Reset();
    pThis->tItems = *pItems;
    for (unsigned int i = 0; i < pThis->tItems.nCount; ++i)
    {
        Item_140EE3940* pItem = pThis->tItems.ppItems[i];
        pThis->nTotalWeight += pItem->nWeight;
        pThis->bAnyIndexed |= pItem->nIndex != g_0000000141D38140;
    }
    if (!sub_0000000140EE3A20(pThis))
    {
        pThis->Reset();
        return false;
    }
    return pThis->nTotalWeight > 0;
}
