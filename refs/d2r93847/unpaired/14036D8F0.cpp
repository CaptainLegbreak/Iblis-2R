#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemDataStrc { unsigned char pad0000[0x18]; unsigned int dwItemFlags; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500
// 0x000000014036D8F0
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
#line 736 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return;
    D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 743 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pData);
    if (pData)
    {
        const unsigned int dwOldFlags = pData->dwItemFlags;
        if (bSet)
            pData->dwItemFlags = dwOldFlags | dwFlag;
        else
            pData->dwItemFlags = dwOldFlags & ~dwFlag;
    }
}
