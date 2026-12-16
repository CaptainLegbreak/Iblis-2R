// Search callback: keeps the item with the smallest key above the floor as the best, and the smallest key
// at or below the floor as the fallback; counts every item seen. A missing item counts as key 0xFFFFFFFF.
struct Item_1403AE280
{
    char unk0x00[0x08];
    unsigned int nKey;   // 0x08
};

struct Search_1403AE280
{
    Item_1403AE280* pBest;      // 0x00
    unsigned int nBestKey;      // 0x08
    char unk0x0C[0x04];
    Item_1403AE280* pFallback;  // 0x10
    unsigned int nFallbackKey;  // 0x18
    unsigned int nFloor;        // 0x1C
    unsigned int nSeen;         // 0x20
};

struct Context_1403AE280
{
    char unk0x00[0x18];
    Search_1403AE280* pSearch;   // 0x18
};

// 0x00000001403AE280
int sub_00000001403AE280(Context_1403AE280* pContext, Item_1403AE280* pItem)
{
    Search_1403AE280* pSearch = pContext->pSearch;
    unsigned int nKey = 0xFFFFFFFF;
    if (pItem)
        nKey = pItem->nKey;
    if (nKey > pSearch->nFloor && nKey < pSearch->nBestKey)
    {
        ++pSearch->nSeen;
        pSearch->nBestKey = nKey;
        pSearch->pBest = pItem;
        return 1;
    }
    if (nKey <= pSearch->nFallbackKey)
    {
        pSearch->nFallbackKey = nKey;
        pSearch->pFallback = pItem;
    }
    ++pSearch->nSeen;
    return 1;
}
