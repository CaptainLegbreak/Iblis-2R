// After Iblis-Codex's INVENTORY_PlaceItemInSocket (1.14d, Source/D2Common/INVENTORY/Inventory.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListExStrc
{
    char _unk0x000[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x020[0xB30 - 0x20];
    unsigned int StatFlags[1];              // 0xB30: one bit per states.txt row
};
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
    char unk0x10[0x08];
    int dwItemFlags;                        // 0x18
    char unk0x1C[0x84];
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
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0: states.txt rows
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x0000000140284D40
// iblis: differs its own source (submitted 2026-12-23) returns int and takes the item; the older declarations ignore the result
void sub_000000014027E470(D2UnitStrc* pUnit, int nX);   // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc* pUnit, int nY);   // 0x000000014027E4E0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
        {
            D2StatListExStrc* pStatList = pUnit->stats;
            if (pStatList && pStatList->dwFlags < 0)
                return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
        }
        break;
    }
    return 0;
}
inline D2ItemExtraDataStrc* INVENTORY_GetItemExtraInline(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->pExtraData;
    return 0;
}
inline D2ItemExtraDataStrc* INVENTORY_GetItemExtraTyped(D2UnitStrc* pItem)
{
    const int nType = pItem ? pItem->dwUnitType : 6;
    if (nType == 4 && pItem->pItemData)
        return &pItem->pItemData->pExtraData;
    return 0;
}
inline void INVENTORY_LinkItem(D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    D2ItemExtraDataStrc* pItemExtraData = INVENTORY_GetItemExtraInline(pItem);
    if (!pItemExtraData)
        return;

    if (pInventory->pLastItem)
    {
        D2ItemExtraDataStrc* pLastItemExtraData = INVENTORY_GetItemExtraInline(pInventory->pLastItem);
        if (pLastItemExtraData)
            pLastItemExtraData->pNextItem = pItem;
    }
    else
    {
        pInventory->pFirstItem = pItem;
    }

    pItemExtraData->pPreviousItem = pInventory->pLastItem;
    pInventory->pLastItem = pItem;
    pItemExtraData->pParentInv = pInventory;
}
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return (pItem->pItemData->dwItemFlags & nFlag) != 0;
    return 0;
}
inline void ITEMS_SetOwnerId(D2UnitStrc* pItem, int nOwnerGUID)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->dwOwnerGUID = nOwnerGUID;
}

// Puts an item into a socket of the item that owns the inventory.
// 0x0000000140285CC0
int INVENTORY_PlaceItemInSocket(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nUnused)
{
    if (!pInventory)
        return 0;

    if (pInventory->dwSignature != 0x1020304)
        return 0;

    D2UnitStrc* pOwner = pInventory->pOwner;
    if (!pOwner)
        return 1;

    int nItemType;
    if (!pItem || (nItemType = pItem->dwUnitType) != 4)
        return 0;

    if (!STATES_CheckState(pOwner, 209) && (!pOwner ? 6 : pOwner->dwUnitType) != nItemType)
        return 1;

    D2ItemExtraDataStrc* pItemExtraData = INVENTORY_GetItemExtraInline(pItem);
    if (!pItemExtraData)
        return 0;

    INVENTORY_RemoveItem(pItem);
    INVENTORY_LinkItem(pInventory, pItem);

    if (!ITEMS_CheckItemFlag(pItem, 0x80000000))
    {
        sub_000000014027E470(pItem, pInventory->nItemCount);
        sub_000000014027E4E0(pItem, 0);
    }

    pItemExtraData->nNodePos = 0;
    pItemExtraData->nNodePosOther = 1;
    ++pInventory->nItemCount;

    ITEMS_SetOwnerId(pItem, -1);
    return 1;
}
