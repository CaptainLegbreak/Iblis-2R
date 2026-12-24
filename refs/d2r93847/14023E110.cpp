// 0x00000001403886D0 Source/D2Common/Inventory/Inventory.cpp
// Adapted from D2MOO (MIT) body-slot lookup; object fields follow the x64 layout.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryGridInfoStrc;

struct D2InventoryStrc
{
    unsigned int dwSignature;
};

struct D2InventoryGridStrc
{
    unsigned char pad0000[0x18];
    D2UnitStrc** ppItems;
};

D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, const D2InventoryGridInfoStrc* pInfo); // 0x000000014038B070
extern D2InventoryGridInfoStrc gBodyLocInventoryGridInfo; // 0x000000014237B620

// 0x00000001403886D0
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (!pInventory)
    {
#line 2085 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory);
        return nullptr;
    }

#line 2095 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == 0x1020304);
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;

#line 2101 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(nBodyLoc >= 0 && nBodyLoc < 13);
    if (static_cast<unsigned int>(nBodyLoc) > 12)
        return nullptr;

    if (D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &gBodyLocInventoryGridInfo))
    {
        if (D2UnitStrc* pItem = pGrid->ppItems[nBodyLoc])
            return pItem;
    }
    return nullptr;
}