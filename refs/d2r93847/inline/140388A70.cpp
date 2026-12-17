#include "D2Assert.h"
struct D2UnitStrc;
struct D2InventoryStrc
{
    int dwSignature;
    unsigned char pad0004[0x40-4];
    D2UnitStrc* pCursorItem;
};
// 0x0000000140388A70
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory)
{
#line 2543 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory);
    if (pInventory)
    {
#line 2553 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory->dwSignature == 0x01020304);
        if (pInventory->dwSignature == 0x01020304)
            return pInventory->pCursorItem;
    }
    return nullptr;
}
