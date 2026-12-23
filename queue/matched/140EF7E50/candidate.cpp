struct Item_140EF7E50
{
    char pad00[0x10];
    int nCount;                     // 0x10
};

struct Info_140EF7E50
{
    char pad00[0x0C];
    int nWidth;                     // 0x0C
    int nHeight;                    // 0x10
};

struct State_140EF7E50
{
    char pad00[0x78];
};

struct Owner_140EF7E50
{
    char pad00[0x60];
    unsigned int nItems;            // 0x60
    char tStorage[0x14];            // 0x64; inline storage, aligned up to 8 for the item pointers
    char t78[8];                    // 0x78
    Info_140EF7E50* pInfo;          // 0x80
    Item_140EF7E50* pCurrent;       // 0x88
    int nTotal;                     // 0x90
    int nTotalWidth;                // 0x94
    int nTotalHeight;               // 0x98
    char pad9C[0xA0 - 0x9C];
    void* pContext;                 // 0xA0
};

struct Set_0000000140EE9210;
void sub_0000000140EF8030(Set_0000000140EE9210* pSet, void* pArg);   // 0x0000000140EF8030

// Walks the items, hands each one to the context and adds up the totals.
// 0x0000000140EF7E50
bool sub_0000000140EF7E50(Owner_140EF7E50* pThis)
{
    for (unsigned int i = 0; i < pThis->nItems; ++i)
    {
        Item_140EF7E50** ppItems = (Item_140EF7E50**)(((unsigned long long)pThis->tStorage + 7) & ~7ull);
        Item_140EF7E50* pItem = ppItems[i];
        int nCount = pItem->nCount;
        pThis->pCurrent = pItem;
        sub_0000000140EF8030((Set_0000000140EE9210*)pThis->pContext, pThis->t78);
        pThis->nTotal += nCount;
        pThis->nTotalWidth += nCount * pThis->pInfo->nWidth;
        pThis->nTotalHeight += nCount * pThis->pInfo->nHeight;
    }
    return true;
}
