// After Iblis-Codex's INVENTORY_RemoveItem (1.14d, Source/D2Common/INVENTORY/Inventory.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2UnitStrc;
struct StatList;
struct D2InventoryGridStrc
{
    D2UnitStrc* pItem;                      // 0x00
    D2UnitStrc* pLastItem;                  // 0x08
    char unk0x10[0x10];
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pFirstItem;                 // 0x10
    D2UnitStrc* pLastItem;                  // 0x18
    D2InventoryGridStrc* pGrids;            // 0x20
    unsigned long long nGridCount;          // 0x28
    char unk0x30[0x08];
    int dwLeftItemGUID;                     // 0x38
    D2UnitStrc* pCursorItem;                // 0x40
    int dwOwnerGuid;                        // 0x48
    int nItemCount;                        // 0x4C
};
struct D2InventoryPairStrc
{
    D2UnitStrc* pFirstItem;                 // 0x00
    D2UnitStrc* pLastItem;                  // 0x08
};
struct D2ItemExtraDataStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
    D2UnitStrc* pPreviousItem;              // 0x08
    D2UnitStrc* pNextItem;                  // 0x10
    char nNodePos;                          // 0x18
    char nNodePosOther;                     // 0x19
};
struct D2ItemDataStrc
{
    char unk0x00[0x0C];
    int dwOwnerGUID;                        // 0x0C
    char unk0x10[0x90];
    D2ItemExtraDataStrc pExtraData;         // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

void sub_0000000140284AE0(D2UnitStrc* pItem, D2InventoryGridStrc* pGrid, int bMultiCell);   // 0x0000000140284AE0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850

inline D2ItemExtraDataStrc* ITEMS_GetExtraDataFromItem(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->pExtraData;
    return 0;
}
inline void INVENTORY_UnlinkItem(D2InventoryPairStrc* pPair, D2UnitStrc* pItem)
{
    const int nType = pItem ? pItem->dwUnitType : -1;
    if (nType != 4)
        return;
    D2ItemExtraDataStrc* pExtra = ITEMS_GetExtraDataFromItem(pItem);
    if (!pExtra)
        return;
    if (!pExtra->pPreviousItem)
    {
        if (pPair->pFirstItem == pItem)
            pPair->pFirstItem = pExtra->pNextItem;
    }
    else
    {
        D2ItemExtraDataStrc* pPrevious = ITEMS_GetExtraDataFromItem(pExtra->pPreviousItem);
        if (pPrevious)
            pPrevious->pNextItem = pExtra->pNextItem;
    }
    if (!pExtra->pNextItem)
    {
        if (pPair->pLastItem == pItem)
            pPair->pLastItem = pExtra->pPreviousItem;
    }
    else
    {
        D2ItemExtraDataStrc* pNext = ITEMS_GetExtraDataFromItem(pExtra->pNextItem);
        if (pNext)
            pNext->pPreviousItem = pExtra->pPreviousItem;
    }
    pExtra->pNextItem = 0;
    pExtra->pPreviousItem = 0;
}
inline void ITEMS_SetOwnerId(D2UnitStrc* pItem, int nOwnerGUID)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->dwOwnerGUID = nOwnerGUID;
}
inline void STATLIST_ExpireUnitStatlist(D2UnitStrc* pOwner, D2UnitStrc* pUnit)
{
    D2_ASSERT(pOwner->dwUnitType < 6);
    if (pUnit && pUnit->stats)
        sub_0000000140252850(pUnit->nItemsTxtVersion, pUnit->stats);
}

// Takes an item out of the inventory that holds it: off its grid, out of the item list (or off the cursor), and
// drops the owner's hold on it.
// 0x0000000140284D40
int INVENTORY_RemoveItem(D2UnitStrc* pItem)
{
    const int nType = pItem ? pItem->dwUnitType : -1;
    if (nType == 4)
    {
        D2ItemExtraDataStrc* pExtra = ITEMS_GetExtraDataFromItem(pItem);
        if (!pExtra)
            return 0;
        D2InventoryStrc* pInventory = pExtra->pParentInv;
        if (!pInventory)
            return 0;
        if (pInventory->dwSignature != 0x1020304)
            return 0;
        if (pExtra->nNodePos > 0)
        {
            const unsigned long long nGrid = pExtra->nNodePos - 1;
            if (pInventory->nGridCount > nGrid)
                sub_0000000140284AE0(pItem, &pInventory->pGrids[nGrid], nGrid >= 1);
        }
        if (pInventory->pCursorItem == pItem)
        {
            pInventory->pCursorItem = 0;
        }
        else
        {
            INVENTORY_UnlinkItem((D2InventoryPairStrc*)&pInventory->pFirstItem, pItem);
            --pInventory->nItemCount;
        }
        pExtra->pParentInv = 0;
        pExtra->nNodePos = 0;
        pExtra->nNodePosOther = 0;
        ITEMS_SetOwnerId(pItem, -1);
        if (pInventory->pOwner)
            STATLIST_ExpireUnitStatlist(pInventory->pOwner, pItem);
        if (pInventory->dwLeftItemGUID == (!pItem ? -1 : pItem->dwUnitId))
            pInventory->dwLeftItemGUID = -1;
        return 1;
    }
    return 0;
}
