#include "D2Assert.h"
struct D2UnitStrc;
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct D2ItemDataStrc { unsigned char pad0000[4]; D2SeedStrc tItemSeed; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500
// 0x000000014036CC80
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem)
{
#line 376 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 388 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pData);
    if (pData)
        return &pData->tItemSeed;
    return nullptr;
}
