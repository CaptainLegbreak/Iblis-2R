// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct D2InventoryGridStrc
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, GridInfo* pInfo);   // 0x0000000140285100
// iblis: differs the same object under the type this unit uses
int IsA(void* pItem, int nItemType);   // 0x0000000140273980

// The masked flags themselves, not a bool.
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

// Hands back the item in either hand that is usable and of item type 51.
// 0x0000000140288380
int sub_0000000140288380(D2InventoryStrc* pInventory, D2UnitStrc** ppItem)
{
    if (!pInventory)
        return 0;
    if (ppItem)
        *ppItem = nullptr;

    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (ITEMS_CanBeEquipped(pItem) && IsA(pItem, 51))
    {
        if (ppItem)
            *ppItem = pItem;
        return 1;
    }

    pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (ITEMS_CanBeEquipped(pItem) && IsA(pItem, 51))
    {
        if (ppItem)
            *ppItem = pItem;
        return 1;
    }
    return 0;
}
