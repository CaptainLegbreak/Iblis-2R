// For players, monsters and missiles whose dynamic path has the flag at 0x260 set, restores the dynamic path's first word from 0x2A0.
// Tiles are not allowed here.
#include "D2Assert.h"

struct D2DynamicPathStrc
{
    unsigned long long nCurrent;            // 0x000
    char pad0x008[0x260 - 0x8];
    unsigned char bSaved;                   // 0x260
    char pad0x261[0x2A0 - 0x261];
    unsigned long long nSaved;              // 0x2A0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

// 0x000000014026C3F0
void sub_000000014026C3F0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);

    unsigned int nType = pUnit->dwUnitType;
    if (nType <= UNIT_MISSILE && nType != UNIT_OBJECT)
    {
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        if (pPath && pPath->bSaved)
            pPath->nCurrent = pPath->nSaved;
    }
}
