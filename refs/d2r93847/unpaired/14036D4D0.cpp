#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemDataStrc { unsigned char pad0000[0x18]; unsigned int dwItemFlags; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500
static __forceinline unsigned int GetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
#line 708 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;
    D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 720 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pData);
    if (pData)
        return pData->dwItemFlags & dwFlag;
    return 0;
}

// 0x000000014036D4D0
bool ITEMS_HasHighItemFlag(D2UnitStrc* pItem)
{
    return GetItemFlag(pItem, 0x80000000u) != 0;
}
