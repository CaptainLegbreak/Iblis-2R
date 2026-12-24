// 0x00000001403885E0  Source/D2Common/Inventory/Inventory.cpp
// Based on Iblis-Codex INVENTORY_GetCompositItem (Source/D2Common/INVENTORY/Inventory.cpp): the body-location item
// that supplies a graphics component (a one-handed weapon fills the left or right hand by whether it is the main
// weapon). D2R asserts the inventory signature.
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
D2UnitStrc* sub_0000000140387690(D2InventoryStrc* pInventory);   // 0x0000000140387690
unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pItem);   // 0x00000001403731F0
unsigned char ITEMS_GetComponent(D2UnitStrc* pItem);   // 0x000000014036F000

// 0x00000001403885E0
D2UnitStrc* INVENTORY_GetCompositItem(D2InventoryStrc* pInventory, unsigned char nComponent)
{
#line 2327 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory);
    if (!pInventory)
    {
        return nullptr;
    }

#line 2337 "D2Common\\src\\Inventory\\Inventory.cpp"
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

    D2UnitStrc* pLeftHandItem = sub_0000000140387690(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pInventoryGrid->ppItems[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pLeftHandItem)
                    {
                        return pItem;
                    }
                }
                else if (nComponent == 5 && pItem == pLeftHandItem)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                {
                    return pItem;
                }
            }
        }
    }

    return nullptr;
}
