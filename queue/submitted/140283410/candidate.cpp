#include "D2Assert.h"

struct D2ActiveRoomStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x178 - 0x40];
    int cachedType;                          // 0x178
    int cachedKind;                       // 0x17C
    int width;                             // 0x180
    int height;                             // 0x184
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int UNITS_GetCollisionMask(D2UnitStrc* pUnit);   // 0x000000014027E8B0
int sub_000000014026AB30(D2UnitStrc* pUnit, int bForce);   // 0x000000014026AB30
// iblis: differs the same object, seen through the types this unit names
void sub_000000014026A880(D2UnitStrc* pUnit);   // 0x000000014026A880
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
int sub_0000000140282CA0(int nX, int nY, int nSize, int nEndX, int nEndY, int nEndSize, D2ActiveRoomStrc* pRoom, int nMask);   // 0x0000000140282CA0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

__forceinline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// The unit's size is kept with the type and class it was read for.
__forceinline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}

// Tests the line between two units for collisions, with their own footprints lifted while it does.
// After Iblis-Codex's UNITS_TestCollisionBetweenInteractingUnits.
// 0x0000000140283410
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask)
{
    if (!pUnit1 || !pUnit2)
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit1);
    if (!pRoom)
    {
        return 0;
    }

    const int nX1 = UNITS_GetXPosition(pUnit1);
    const int nY1 = UNITS_GetYPosition(pUnit1);
    const int nX2 = UNITS_GetXPosition(pUnit2);
    const int nY2 = UNITS_GetYPosition(pUnit2);
    int bRemoved1 = 0;
    int bRemoved2 = 0;
    if (UNITS_GetCollisionMask(pUnit1) & nCollisionMask)
    {
        bRemoved1 = sub_000000014026AB30(pUnit1, 0);
    }
    if (UNITS_GetCollisionMask(pUnit2) & nCollisionMask)
    {
        bRemoved2 = sub_000000014026AB30(pUnit2, 0);
    }

    const int nResult = sub_0000000140282CA0(nX1, nY1, UNITS_GetUnitSizeX(pUnit1), nX2, nY2, UNITS_GetUnitSizeX(pUnit2), pRoom, nCollisionMask);
    if (bRemoved1)
    {
        sub_000000014026A880(pUnit1);
    }
    if (bRemoved2)
    {
        sub_000000014026A880(pUnit2);
    }
    return nResult;
}
