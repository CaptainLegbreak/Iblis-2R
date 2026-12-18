#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2UnitStrc;
struct D2ItemDataStrc
{
    unsigned char pad[0x54];
    unsigned char nItemCell;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);             // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500

// 0x000000014036CA10
unsigned char sub_000000014036CA10(D2UnitStrc* pItem)
{
#line 330 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM);
    if (pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM)
    {
        D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
#line 342 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pItemData);
        if (pItemData)
        {
            return pItemData->nItemCell;
        }
    }
    return 0;
}

