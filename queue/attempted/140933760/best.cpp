struct Item_140933760;
void sub_000000014094B0D0(Item_140933760** ppBegin, Item_140933760** ppEnd);   // 0x000000014094B0D0

struct View_140933760
{
    char pad00[0x28];
    float vNormal[3];                       // 0x28
    char pad34[4];
    float vPosition[3];                     // 0x38
    char pad44[0x50 - 0x44];
};
struct Layer_140933760
{
    char pad00[0x38];
    int nLayer;                             // 0x38
};
struct Item_140933760
{
    char pad00[0x1C];
    float vMin[3];                          // 0x1C
    float vMax[3];                          // 0x28
    char pad34[0x40 - 0x34];
    unsigned long long nSortKey;            // 0x40
    Layer_140933760** ppLayer;              // 0x48
};
struct ItemList_140933760
{
    Item_140933760** ppItems;               // 0x00
    unsigned int nCount;                    // 0x08
};
struct Renderer_140933760
{
    char pad00[0x28];
    View_140933760* pViews;                 // 0x28
    char pad30[0x58 - 0x30];
    int bSortByDepth;                       // 0x58
};

// Sorts a view's items back to front: each key holds the inverted layer above the item's sortable depth along the
// view's normal.
// 0x0000000140933760
void sub_0000000140933760(Renderer_140933760* pThis, unsigned int nView, ItemList_140933760* pList)
{
    if (!pThis->bSortByDepth)
        return;
    View_140933760* pViews = pThis->pViews;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        Item_140933760* pItem = pList->ppItems[i];
        const View_140933760& tView = pViews[nView];
        float fDepth = 0.0f;
        fDepth += (tView.vPosition[0] - (pItem->vMax[0] + pItem->vMin[0]) * 0.5f) * tView.vNormal[0];
        fDepth += (tView.vPosition[1] - (pItem->vMax[1] + pItem->vMin[1]) * 0.5f) * tView.vNormal[1];
        fDepth += (tView.vPosition[2] - (pItem->vMax[2] + pItem->vMin[2]) * 0.5f) * tView.vNormal[2];
        unsigned int nBits = *(unsigned int*)&fDepth;
        unsigned int nMask = (unsigned int)((int)nBits >> 31) | 0x80000000;
        unsigned int nLayer = 0x7FFFFFFF - (*pItem->ppLayer)->nLayer;
        pItem->nSortKey = (unsigned long long)(nBits ^ nMask) | ((unsigned long long)nLayer << 32);
    }
    sub_000000014094B0D0(pList->ppItems, pList->ppItems + pList->nCount);
}
