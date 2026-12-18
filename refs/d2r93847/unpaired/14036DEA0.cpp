#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemDataStrc { unsigned char pad0000[0x5C]; unsigned char nField5C; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc*); // 0x000000014034A500
// 0x000000014036DEA0
void ITEMS_SetDataField5C(D2UnitStrc* pItem, unsigned char nValue)
{
#line 1055 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (pItem && UNITS_GetUnitType(pItem) == 4)
    {
        D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 1062 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pData);
        if (pData)
            pData->nField5C = nValue;
    }
}
