struct Item_1408C1EF0;
void sub_00000001408D97A0(Item_1408C1EF0** ppBegin, Item_1408C1EF0** ppEnd);   // 0x00000001408D97A0

struct View_1408C1EF0
{
    char pad00[0x28];
    float vNormal[3];                       // 0x28
    char pad34[4];
    float vPosition[3];                     // 0x38
    char pad44[0x50 - 0x44];
};
struct Layer_1408C1EF0
{
    char pad00[0x38];
    int nLayer;                             // 0x38
};
struct Item_1408C1EF0
{
    char pad00[0x1C];
    float vMin[3];                          // 0x1C
    float vMax[3];                          // 0x28
    char pad34[0x40 - 0x34];
    unsigned long long nSortKey;            // 0x40
    Layer_1408C1EF0** ppLayer;              // 0x48
};
struct ItemList_1408C1EF0
{
    Item_1408C1EF0** ppItems;               // 0x00
    unsigned int nCount;                    // 0x08
};
struct Renderer_1408C1EF0
{
    char pad00[0x28];
    View_1408C1EF0* pViews;                 // 0x28
    char pad30[0x58 - 0x30];
    int bSortByDepth;                       // 0x58
};

// Sorts a view's items back to front: each key holds the inverted layer above the item's sortable depth along the
// view's normal.
// 0x00000001408C1EF0
void sub_00000001408C1EF0(Renderer_1408C1EF0* pThis, unsigned int nView, ItemList_1408C1EF0* pList)
{
    if (!pThis->bSortByDepth)
        return;
    View_1408C1EF0* pViews = pThis->pViews;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        Item_1408C1EF0* pItem = pList->ppItems[i];
        const View_1408C1EF0& tView = pViews[nView];
        float fDepth = 0.0f;
        fDepth += (tView.vPosition[0] - (pItem->vMax[0] + pItem->vMin[0]) * 0.5f) * tView.vNormal[0];
        fDepth += (tView.vPosition[1] - (pItem->vMax[1] + pItem->vMin[1]) * 0.5f) * tView.vNormal[1];
        fDepth += (tView.vPosition[2] - (pItem->vMax[2] + pItem->vMin[2]) * 0.5f) * tView.vNormal[2];
        unsigned int nBits = *(unsigned int*)&fDepth;
        unsigned int nMask = (unsigned int)((int)nBits >> 31) | 0x80000000;
        unsigned int nLayer = 0x7FFFFFFF - (*pItem->ppLayer)->nLayer;
        pItem->nSortKey = (unsigned long long)(nBits ^ nMask) | ((unsigned long long)nLayer << 32);
    }
    sub_00000001408D97A0(pList->ppItems, pList->ppItems + pList->nCount);
}
