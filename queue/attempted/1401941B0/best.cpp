// Rebuilds the list of the player's trade-relevant inventory items: id, mode, page, position and one item flag.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10

struct Path_1401941B0
{
    char unk0x00[0x10];
    unsigned short nX;                      // 0x10
    char unk0x12[0x02];
    unsigned short nY;                      // 0x14
};

struct ItemData_1401941B0;

struct Item_1401941B0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x04];
    int nUnitId;                            // 0x08
    int nMode;                              // 0x0C
    ItemData_1401941B0* pItemData;          // 0x10
    char unk0x18[0x20];
    Path_1401941B0* pPath;                  // 0x38
};

struct ItemExtra_1401941B0
{
    char unk0x00[0x10];
    Item_1401941B0* pNextItem;              // 0x10
};

struct ItemData_1401941B0
{
    char unk0x00[0x54];
    unsigned char nFlag;                    // 0x54
    unsigned char nPage;                    // 0x55
    char unk0x56[0xA0 - 0x56];
    ItemExtra_1401941B0 tExtra;             // 0xA0
};

struct Inventory_1401941B0
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0x0C];
    Item_1401941B0* pFirstItem;             // 0x10
};

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0

struct TradeItem_1401941B0
{
    int nUnitId;
    int nMode;
    int nPage;
    unsigned short nX;
    unsigned short nY;
    int nFlag;

    TradeItem_1401941B0() {}
    TradeItem_1401941B0& operator=(const TradeItem_1401941B0& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct TradeList_1401941B0
{
    TradeItem_1401941B0* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern TradeList_1401941B0 g_0000000141E14978;   // 0x0000000141E14978
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC

void sub_000000014019B070(void* pUnused, unsigned long long nRequired);   // 0x000000014019B070

// An item lying in its owner's inventory or stash grid.
__forceinline bool IsStored_1401941B0(Item_1401941B0* pItem)
{
    if (pItem->nMode == 0 && pItem->pItemData)
    {
        if (pItem->pItemData->nPage == 0 || pItem->pItemData->nPage == 3)
            return true;
    }
    return false;
}

// 0x00000001401941B0
void sub_00000001401941B0()
{
    Unit* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    g_0000000141E14978.nCount = 0;
    Inventory_1401941B0* pInventory = (Inventory_1401941B0*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
    if (!pInventory || pInventory->nSignature != 0x1020304)
        return;
    for (Item_1401941B0* pItem = pInventory->pFirstItem; pItem; )
    {
        if (pItem->nUnitType != 4)
            break;
        int nMode = pItem->nMode;
        bool bListed = IsStored_1401941B0(pItem);
        if (nMode == 2)
            bListed = true;
        if (bListed | (nMode == 1))
        {
            TradeItem_1401941B0 tItem;
            tItem.nUnitId = pItem->nUnitId;
            tItem.nMode = nMode;
            tItem.nPage = pItem->pItemData ? pItem->pItemData->nPage : 0xFF;
            tItem.nX = pItem->pPath->nX;
            tItem.nY = pItem->pPath->nY;
            tItem.nFlag = pItem->pItemData ? pItem->pItemData->nFlag : 0;
            TradeList_1401941B0& tList = g_0000000141E14978;
            if (tList.nCount == tList.nCapacity)
                sub_000000014019B070(&tList, tList.nCount + 1);
            tList.pData[tList.nCount] = tItem;
            ++tList.nCount;
        }
        if (pItem->nUnitType != 4 || !pItem->pItemData)
            break;
        ItemExtra_1401941B0* pExtra = &pItem->pItemData->tExtra;
        if (!pExtra)
            break;
        pItem = pExtra->pNextItem;
    }
}
