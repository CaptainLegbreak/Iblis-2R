// 0x0000000140388780  INVENTORY_GetCommandQueue (D2MOO D2Inventory.cpp): the inventory's first node
// mxl2012-d2r lists it with the corpse removal path.
#include "D2Assert.h"

struct D2InventoryNodeStrc;

struct D2InventoryStrc
{
    int dwSignature;                                 // +0x00
    char _unk0x04[0x4C];
    D2InventoryNodeStrc* pFirstNode;                 // +0x50
};

// 0x0000000140388780
D2InventoryNodeStrc* INVENTORY_GetCommandQueue(D2InventoryStrc* pInventory)
{
    if (!pInventory)
    {
#line 4245 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory);
        return nullptr;
    }

#line 4255 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == 0x1020304);
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;

    return pInventory->pFirstNode;
}
