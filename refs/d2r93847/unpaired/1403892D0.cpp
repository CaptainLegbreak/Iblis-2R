#include "D2Assert.h"
struct D2UnitStrc;
struct D2InventoryStrc
{
    int dwSignature;
    unsigned char pad0004[0x60-4];
    int nCorpseCount;
};
// 0x00000001403892D0
int INVENTORY_GetCorpseCount(const D2InventoryStrc* pInventory)
{
#line 4301 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory);
    if (pInventory)
    {
#line 4311 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pInventory->dwSignature == 0x01020304);
        if (pInventory->dwSignature == 0x01020304)
            return pInventory->nCorpseCount;
    }
    return 0;
}
