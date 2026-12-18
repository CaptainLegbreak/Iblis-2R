// 0x0000000140385BE0  Source/D2Common/Inventory/Inventory.cpp
// Shaped after Iblis-Codex's INVENTORY_CheckEquipmentForWeaponByClass (1.14d); D2R checks both hands for an
// equippable item of type 51 and hands it back.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryGridInfo;

struct D2InventoryStrc
{
    int dwSignature;                                 // +0x00
};

struct D2InventoryGridStrc
{
    char _unk0x00[0x18];
    D2UnitStrc** ppItems;                            // +0x18
};

extern D2InventoryGridInfo gBodyLocInventoryGridInfo; // 0x000000014237B620
// iblis: differs the tree names this record D2InventoryGridInfoStrc for the global and D2InventoryGridInfo in INVENTORY_GetGrid; one type here
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, const D2InventoryGridInfo* pInfo); // 0x000000014038B070
int ITEMS_CanBeEquipped(D2UnitStrc* pItem);   // 0x000000014036AD20
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890

static __forceinline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
#line 2095 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == 0x1020304);
    if (pInventory->dwSignature != 0x1020304)
    {
        return nullptr;
    }

    D2InventoryGridStrc* pInventoryGrid = INVENTORY_GetGrid(pInventory, 0, &gBodyLocInventoryGridInfo);
    if (!pInventoryGrid)
    {
        return nullptr;
    }

    return pInventoryGrid->ppItems[nBodyLoc];
}

// 0x0000000140385BE0
int sub_0000000140385BE0_FindHandItem(D2InventoryStrc* pInventory, D2UnitStrc** ppItem)
{
#line 3370 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory);
    if (!pInventory)
    {
        return 0;
    }

    if (ppItem)
    {
        *ppItem = nullptr;
    }

    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (ITEMS_CanBeEquipped(pItem) && ITEMS_CheckItemTypeId(pItem, 51))
    {
        if (ppItem)
        {
            *ppItem = pItem;
        }
        return 1;
    }

    pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (ITEMS_CanBeEquipped(pItem) && ITEMS_CheckItemTypeId(pItem, 51))
    {
        if (ppItem)
        {
            *ppItem = pItem;
        }
        return 1;
    }

    return 0;
}
