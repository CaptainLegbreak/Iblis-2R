struct Index_140E5F670
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Item_140E5F670
{
    int n00;                            // 0x00
    unsigned int nWeight;               // 0x04
    char pad08[0x54];
    int nIndex;                         // 0x5C
};

struct ItemSpan_140E5F670
{
    Item_140E5F670** ppItems;           // 0x00
    unsigned int nCount;                // 0x08
    unsigned int pad0C;
};

struct State_140E60310
{
    char pad00[0x08];
    int n08;                            // 0x08
    char pad0C[0x14];
    int n20;                            // 0x20
    char pad24[0x14];
    ItemSpan_140E5F670 tItems;          // 0x38
    unsigned int nTotalWeight;          // 0x48
    char pad4C[0x0C];
    int n58;                            // 0x58
    char pad5C[0x04];
    bool bAnyIndexed;                   // 0x60
    char pad61[0x0F];
    int n70;                            // 0x70
    char pad74[0x14];
    long volatile nReady;               // 0x88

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

void sub_0000000140E60310(State_140E60310* pThis, bool bContinue);   // 0x0000000140E60310
bool sub_0000000140E5F750(State_140E60310* pThis);   // 0x0000000140E5F750

// Takes a new set of items: totals their weights and notes whether any has an index, then prepares the picker;
// true when it is ready and the total weight is positive.
// 0x0000000140E5F670
bool sub_0000000140E5F670(State_140E60310* pThis, const ItemSpan_140E5F670* pItems)
{
    if (!pThis->nReady)
        sub_0000000140E60310(pThis, true);
    else
        pThis->Reset();
    pThis->tItems = *pItems;
    ItemSpan_140E5F670* pSpan = &pThis->tItems;
    for (unsigned int i = 0, n = pThis->tItems.nCount; i < n; ++i)
    {
        Item_140E5F670* pItem = pSpan->ppItems[i];
        pThis->nTotalWeight += pItem->nWeight;
        pThis->bAnyIndexed |= pItem->nIndex != (*(Index_140E5F670*)&g_0000000141C48F60).nValue;
    }
    if (!sub_0000000140E5F750(pThis))
    {
        pThis->Reset();
        return false;
    }
    return pThis->nTotalWeight > 0;
}
