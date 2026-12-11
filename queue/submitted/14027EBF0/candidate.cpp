// UNITS_GetRoom, from Iblis-Codex's 1.14d body (0x00620BB0, Source/D2Common/UNITS/Units.cpp).
// PATH_GetRoom lives in Path.cpp; the retail build's link-time code generation inlined it here, so it is defined
// inline in this unit to reproduce that (docs/MATCHING_LESSONS.md, "LTCG").
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2DynamicPathStrc
{
    char pad0x00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pPath)
{
    return pPath->pRoom;
}

// 0x000000014027EBF0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetRoom(pUnit->pDynamicPath);
        }
        return 0;
    }
}
