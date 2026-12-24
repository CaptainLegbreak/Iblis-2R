struct Item_140E73B20
{
    char pad00[0x10];
    int nCount;                     // 0x10
};

struct Info_140E73B20
{
    char pad00[0x0C];
    int nWidth;                     // 0x0C
    int nHeight;                    // 0x10
};

struct State_140E73B20
{
    char pad00[0x78];
};

struct Owner_140E73B20
{
    char pad00[0x60];
    unsigned int nItems;            // 0x60
    char tStorage[0x14];            // 0x64; inline storage, aligned up to 8 for the item pointers
    char t78[8];                    // 0x78
    Info_140E73B20* pInfo;          // 0x80
    Item_140E73B20* pCurrent;       // 0x88
    int nTotal;                     // 0x90
    int nTotalWidth;                // 0x94
    int nTotalHeight;               // 0x98
    char pad9C[0xA0 - 0x9C];
    void* pContext;                 // 0xA0
};

struct Set_0000000140E64EE0;
void sub_0000000140E73D00(Set_0000000140E64EE0* pSet, void* pArg);   // 0x0000000140E73D00

// Walks the items, hands each one to the context and adds up the totals.
// 0x0000000140E73B20
bool sub_0000000140E73B20(Owner_140E73B20* pThis)
{
    for (unsigned int i = 0; i < pThis->nItems; ++i)
    {
        Item_140E73B20** ppItems = (Item_140E73B20**)(((unsigned long long)pThis->tStorage + 7) & ~7ull);
        Item_140E73B20* pItem = ppItems[i];
        int nCount = pItem->nCount;
        pThis->pCurrent = pItem;
        sub_0000000140E73D00((Set_0000000140E64EE0*)pThis->pContext, pThis->t78);
        pThis->nTotal += nCount;
        pThis->nTotalWidth += nCount * pThis->pInfo->nWidth;
        pThis->nTotalHeight += nCount * pThis->pInfo->nHeight;
    }
    return true;
}
