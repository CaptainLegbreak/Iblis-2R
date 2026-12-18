#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemDataStrc
{
    unsigned char padding[0x34];
    int nItemRow;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500

// 0x000000014036CE70
int sub_000000014036CE70(D2UnitStrc* pItem)
{
#line 4807 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem);
#line 4808 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(UNITS_GetUnitType(pItem) == 4);
    D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 4810 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pData);
    return pData->nItemRow;
}

