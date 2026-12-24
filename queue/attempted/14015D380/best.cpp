// Rebuilds the list of the player's trade-relevant inventory items: id, mode, page, position and one item flag.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290

struct Path_14015D380
{
    char unk0x00[0x10];
    unsigned short nX;                      // 0x10
    char unk0x12[0x02];
    unsigned short nY;                      // 0x14
};

struct ItemData_14015D380;

struct Item_14015D380
{
    int nUnitType;                          // 0x00
    char unk0x04[0x04];
    int nUnitId;                            // 0x08
    int nMode;                              // 0x0C
    ItemData_14015D380* pItemData;          // 0x10
    char unk0x18[0x20];
    Path_14015D380* pPath;                  // 0x38
};

struct ItemExtra_14015D380
{
    char unk0x00[0x10];
    Item_14015D380* pNextItem;              // 0x10
};

struct ItemData_14015D380
{
    char unk0x00[0x54];
    unsigned char nFlag;                    // 0x54
    unsigned char nPage;                    // 0x55
    char unk0x56[0xA0 - 0x56];
    ItemExtra_14015D380 tExtra;             // 0xA0
};

struct Inventory_14015D380
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0x0C];
    Item_14015D380* pFirstItem;             // 0x10
};

struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970

struct TradeItem_14015D380
{
    int nUnitId;
    int nMode;
    int nPage;
    unsigned short nX;
    unsigned short nY;
    int nFlag;

    TradeItem_14015D380() {}
    TradeItem_14015D380& operator=(const TradeItem_14015D380& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct TradeList_14015D380
{
    TradeItem_14015D380* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern TradeList_14015D380 g_0000000141D256F8;   // 0x0000000141D256F8
extern int g_0000000141DD2314;   // 0x0000000141DD2314

void sub_000000014015FD90(void* pUnused, unsigned long long nRequired);   // 0x000000014015FD90

// An item lying in its owner's inventory or stash grid.
__forceinline bool IsStored_14015D380(Item_14015D380* pItem)
{
    if (pItem->nMode == 0 && pItem->pItemData)
    {
        if (pItem->pItemData->nPage == 0 || pItem->pItemData->nPage == 3)
            return true;
    }
    return false;
}

// 0x000000014015D380
void sub_000000014015D380()
{
    Unit* pPlayer = sub_000000014006B290(g_0000000141DD2314);
    g_0000000141D256F8.nCount = 0;
    Inventory_14015D380* pInventory = (Inventory_14015D380*)sub_0000000140236970((Unit_140236970*)pPlayer);
    if (!pInventory || pInventory->nSignature != 0x1020304)
        return;
    for (Item_14015D380* pItem = pInventory->pFirstItem; pItem; )
    {
        if (pItem->nUnitType != 4)
            break;
        int nMode = pItem->nMode;
        bool bListed = IsStored_14015D380(pItem);
        if (nMode == 2)
            bListed = true;
        if (bListed | (nMode == 1))
        {
            TradeItem_14015D380 tItem;
            tItem.nUnitId = pItem->nUnitId;
            tItem.nMode = nMode;
            tItem.nPage = pItem->pItemData ? pItem->pItemData->nPage : 0xFF;
            tItem.nX = pItem->pPath->nX;
            tItem.nY = pItem->pPath->nY;
            tItem.nFlag = pItem->pItemData ? pItem->pItemData->nFlag : 0;
            TradeList_14015D380& tList = g_0000000141D256F8;
            if (tList.nCount == tList.nCapacity)
                sub_000000014015FD90(&tList, tList.nCount + 1);
            tList.pData[tList.nCount] = tItem;
            ++tList.nCount;
        }
        if (pItem->nUnitType != 4 || !pItem->pItemData)
            break;
        ItemExtra_14015D380* pExtra = &pItem->pItemData->tExtra;
        if (!pExtra)
            break;
        pItem = pExtra->pNextItem;
    }
}
