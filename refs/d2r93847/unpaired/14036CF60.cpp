// 0x000000014036CF60  D2Common\src\Items\Items.cpp
// Iblis-Codex ITEMS_GetItemQuality; D2R's item-data getter asserts the unit and its data (as in 0x1403741C0).
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };
enum { ITEMQUAL_NORMAL = 2 };

struct D2UnitStrc;
struct D2ItemDataStrc
{
    int dwQualityNo;   // +0x00
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);                // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);    // 0x000000014034A500

// 0x000000014036CF60
int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
#line 455 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM);
    if (pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM)
    {
        D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
#line 462 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pItemData);
        if (pItemData)
        {
            return pItemData->dwQualityNo;
        }
    }
    return ITEMQUAL_NORMAL;
}
