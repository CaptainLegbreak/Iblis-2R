#include "D2Assert.h"
struct D2UnitStrc;
struct D2InventoryStrc
{
    int dwSignature;
    unsigned char pad0004[0x10-4];
    D2UnitStrc* pFirstItem;
};
// 0x0000000140388C10
D2UnitStrc* INVENTORY_GetFirstItem(const D2InventoryStrc* pInventory)
{

    if (pInventory)
    {
#line 1280 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory->dwSignature == 0x01020304);
        if (pInventory->dwSignature == 0x01020304)
            return pInventory->pFirstItem;
    }
    return nullptr;
}
