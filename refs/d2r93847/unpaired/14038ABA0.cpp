// 0x000000014038ABA0  INVENTORY_GetNextItem (D2MOO D2Inventory.cpp): the next item of the item's inventory list
// D2R asserts the unit type and reads the item's inventory link (item data +0xA0) through an asserting inline.
// mxl2012-d2r lists it with the corpse removal path.
// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc;

struct D2ItemExtraDataStrc
{
    char _unk0x00[0x10];
    D2UnitStrc* pNextItem;                           // +0x10
};

struct D2ItemDataStrc
{
    char _unk0x00[0xA0];
    D2ItemExtraDataStrc tExtraData;                  // +0xA0
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500

static inline D2ItemExtraDataStrc* INVENTORY_GetItemExtraData(D2UnitStrc* pItem)
{
    if (UNITS_GetUnitType(pItem) == 4)
    {
        D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
#line 146 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pItemData);
        if (pItemData)
        {
            return &pItemData->tExtraData;
        }
    }
    return nullptr;
}

// 0x000000014038ABA0
D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (!pItem)
    {
#line 5341 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pItem);
        return nullptr;
    }

#line 5347 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(UNITS_GetUnitType(pItem) == 4);
    if (UNITS_GetUnitType(pItem) == 4)
    {
        D2ItemExtraDataStrc* pItemExtraData = INVENTORY_GetItemExtraData(pItem);
        if (pItemExtraData)
        {
            return pItemExtraData->pNextItem;
        }
#line 5354 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pItemExtraData);
    }
    return nullptr;
}
