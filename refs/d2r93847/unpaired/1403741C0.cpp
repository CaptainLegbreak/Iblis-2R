// 0x00000001403741C0  D2Common\src\Items\Items.cpp
// D2MOO's ITEMS_IsMagSetRarUniCrfOrTmp (MIT); D2R asserts the unit and its item data and switches on the quality.
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };
enum D2C_ItemQualities
{
    ITEMQUAL_INFERIOR = 1, ITEMQUAL_NORMAL, ITEMQUAL_SUPERIOR, ITEMQUAL_MAGIC, ITEMQUAL_SET, ITEMQUAL_RARE,
    ITEMQUAL_UNIQUE, ITEMQUAL_CRAFT, ITEMQUAL_TEMPERED,
};

struct D2UnitStrc;
struct D2ItemDataStrc
{
    int dwQualityNo;   // +0x00
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);                // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);    // 0x000000014034A500

// 0x00000001403741C0
int ITEMS_IsMagSetRarUniCrfOrTmp(D2UnitStrc* pItem)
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
            switch (pItemData->dwQualityNo)
            {
            case ITEMQUAL_MAGIC:
                return 1;
            case ITEMQUAL_SET:
                return 1;
            case ITEMQUAL_RARE:
                return 1;
            case ITEMQUAL_UNIQUE:
                return 1;
            case ITEMQUAL_CRAFT:
                return 1;
            case ITEMQUAL_TEMPERED:
                return 1;
            }
        }
    }
    return 0;
}
