#include "D2Assert.h"

// Adapted from D2MOO ITEMS_CanBeEquipped and ITEMS_CheckItemFlag (MIT).
// The x64 item-data access and assertions are specific to build 93847.
struct D2UnitStrc;

struct D2ItemDataStrc
{
    unsigned char pad0[0x18];
    unsigned int dwItemFlags;
};

D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
int UNITS_GetUnitType(D2UnitStrc*);  // 0x000000014034B9D0

enum : unsigned int
{
    UNIT_ITEM = 4,
    IFLAG_BROKEN = 0x100,
    IFLAG_NOEQUIP = 0x4000,
};

static __forceinline unsigned int CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
#line 708 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(UNITS_GetUnitType(pItem) == UNIT_ITEM);
    if (UNITS_GetUnitType(pItem) == UNIT_ITEM)
    {
        const D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
#line 720 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pData);
        if (pData)
            return pData->dwItemFlags & dwFlag;
    }
    return 0;
}

// 0x000000014036AD20
int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    if (CheckItemFlag(pItem, IFLAG_BROKEN))
        return 0;
    if (CheckItemFlag(pItem, IFLAG_NOEQUIP))
        return 0;
    return 1;
}

