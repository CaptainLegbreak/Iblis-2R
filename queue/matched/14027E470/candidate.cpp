// Sets the static unit's X position; only objects, items and tiles have a static path.
#include "D2Assert.h"

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nXOffset;                           // 0x08
    int nYOffset;                           // 0x0C
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

// 0x000000014027E470
void sub_000000014027E470(D2UnitStrc* pUnit, int nX)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        pUnit->pStaticPath->nXPos = nX;
        return;
    default:
        D2_ASSERT(false);
    }
}
