// Adapted from D2MOO's INVENTORY_GetItemFromBeltSlot (MIT) and the x64 inventory layout.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryGridInfo;

struct D2InventoryStrc
{
    unsigned int dwSignature;
};

struct D2InventoryGridStrc
{
    char pad0[0x18];
    D2UnitStrc** ppItems;
};

constexpr unsigned int INVENTORY_SIGNATURE = 0x01020304;
constexpr int INVGRID_BELT = 1;
constexpr unsigned int BELT_SLOT_COUNT = 16;

extern const D2InventoryGridInfo gBeltInventoryGridInfo; // 0x000000014237B638
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc*, int, const D2InventoryGridInfo*); // 0x000000014038B070

// 0x0000000140388390
D2UnitStrc* INVENTORY_GetItemFromBeltSlot(D2InventoryStrc* pInventory, int nSlotId)
{
    if (!pInventory)
    {
#line 3032 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory);
        return nullptr;
    }

#line 3042 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == INVENTORY_SIGNATURE);
    if (pInventory->dwSignature != INVENTORY_SIGNATURE)
        return nullptr;

    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, INVGRID_BELT, &gBeltInventoryGridInfo);
    if (!pGrid)
        return nullptr;

    if (static_cast<unsigned int>(nSlotId) <= BELT_SLOT_COUNT - 1)
        return pGrid->ppItems[nSlotId];
#line 3054 "D2Common\\src\\Inventory\\Inventory.cpp"
    if ([](...) -> bool
    {
        static D2AssertSite site = { __FILE__, __LINE__ - 2, "", "Verification Failed" };
        return D2_ReportAssert(&site);
    }())
        __debugbreak();
    return nullptr;
}

