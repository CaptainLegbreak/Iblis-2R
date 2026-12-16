// Returns the unit's Y position in 16.16 fixed point: from the static path's tile Y for objects, items and tiles,
// otherwise the dynamic path's precise Y.
#include "D2Assert.h"

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;              // 0x00
    unsigned int dwPrecisionY;              // 0x04
};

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
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

// 0x000000014027E3F0
int sub_000000014027E3F0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos << 16;
    }

    D2_ASSERT(pUnit->pDynamicPath);
    return pUnit->pDynamicPath->dwPrecisionY;
}
