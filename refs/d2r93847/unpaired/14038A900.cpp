// 0x000000014038A900  D2Common Inventory.cpp: the inventory's signature (0 with an assert for no inventory).
#include "D2Assert.h"

struct D2InventoryStrc
{
    int dwSignature;                                 // +0x00
};

// 0x000000014038A900
int sub_000000014038A900(D2InventoryStrc* pInventory)
{
    if (!pInventory)
    {
#line 4367 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory);
        return 0;
    }
    return pInventory->dwSignature;
}
