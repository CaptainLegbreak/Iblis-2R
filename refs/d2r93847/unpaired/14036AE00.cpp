// 0x000000014036AE00  ITEMS_IsCharmUsable (Iblis-Codex Items.cpp, 1.14d 0x00631350 region)
// D2R reads the item data through an asserting accessor (Items.cpp 946/958) and the requirements check takes one
// more argument. mxl2012-d2r: "Charm usable BOOL (item, player): 0x36ae00 (no direct caller) | not broken /
// NOEQUIP (0x36ad20), item type 13 (0x373890(item, 13)), page byte 0" (D2RLoader sends its callers to D2RCore).
// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc;

struct D2ItemDataStrc
{
    char _unk0x00[0x55];
    unsigned char nInvPage;                          // +0x55
};

int ITEMS_CanBeEquipped(D2UnitStrc* pItem);   // 0x000000014036AD20
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
int ITEMS_CheckRequirements(D2UnitStrc* pItem, D2UnitStrc* pUnit, int bEquipping, int* pStrOk, int* pDexOk, int* pLevelOk, int nArg7);   // 0x000000014036BC50

static inline D2ItemDataStrc* ITEMS_GetItemDataChecked(D2UnitStrc* pItem)
{
#line 946 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (pItem && UNITS_GetUnitType(pItem) == 4)
    {
        D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
#line 958 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pItemData);
        return pItemData;
    }
    return nullptr;
}

// 0x000000014036AE00
int ITEMS_IsCharmUsable(D2UnitStrc* pItem, D2UnitStrc* pPlayer)
{
    if (!ITEMS_CanBeEquipped(pItem))
    {
        return 0;
    }

    if (!ITEMS_CheckItemTypeId(pItem, 13))
    {
        return 0;
    }

    D2ItemDataStrc* pItemData = ITEMS_GetItemDataChecked(pItem);
    if (!pItemData)
    {
        return 0;
    }

    if (pItemData->nInvPage != 0)
    {
        return 0;
    }

    if (!ITEMS_CheckRequirements(pItem, pPlayer, 0, nullptr, nullptr, nullptr, 0))
    {
        return 0;
    }

    return 1;
}
