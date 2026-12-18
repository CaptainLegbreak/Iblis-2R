#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemIdStrc { unsigned char aBytes[16]; };
struct D2ItemDataStrc
{
    unsigned char pad0000[0x1C];
    D2ItemIdStrc tItemId;
    bool bHasItemId;
};
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc*); // 0x000000014034A500
// 0x000000014036D280
bool ITEMS_GetItemId(D2UnitStrc* pUnit, D2ItemIdStrc* pId)
{
#line 4832 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 4);
    if (pUnit && UNITS_GetUnitType(pUnit) == 4)
    {
        D2ItemDataStrc* pData = ITEMS_GetItemData(pUnit);
#line 4839 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            *pId = pData->tItemId;
            return pData->bHasItemId;
        }
    }
    *pId = {};
    return false;
}
