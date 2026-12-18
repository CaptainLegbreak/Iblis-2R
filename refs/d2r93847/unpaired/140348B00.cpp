// Releases a unit's collision footprint. Shape from Iblis-Codex's UNITS_FreeCollisionPath (Units.cpp); D2R reads
// the unit size through its cached size accessors (Units.cpp 1723/1735 and 1792/1804) and the position and room
// through the CmnAccess switches.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                         // +0x00
    char _unk0x08[0x8];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
    char _unk0x40[0x138];
    int nCachedUnitType;                             // +0x178
    int nCachedClassId;                              // +0x17C
    int nCachedValueA;                               // +0x180
    int nCachedValueB;                               // +0x184
};

int UNITS_GetCollisionMask(D2UnitStrc* pUnit);   // 0x0000000140349890
int sub_00000001403481E0(D2UnitStrc* pUnit);   // 0x00000001403481E0
int sub_00000001403482C0(D2UnitStrc* pUnit);   // 0x00000001403482C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pDynamicPath);   // 0x0000000140341C30
void sub_0000000140363660(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSizeX, int nSizeY, int nCollisionMask);   // 0x0000000140363660

// 0x000000014034B580
int sub_000000014034B580(D2UnitStrc* pUnit)
{
#line 1723 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);

    if (pUnit->nCachedUnitType == pUnit->dwUnitType && pUnit->nCachedClassId == pUnit->dwClassId)
    {
#line 1735 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pUnit->nCachedValueA == sub_00000001403481E0(pUnit));
    }
    else
    {
        pUnit->nCachedUnitType = pUnit->dwUnitType;
        pUnit->nCachedClassId = pUnit->dwClassId;
        pUnit->nCachedValueA = sub_00000001403481E0(pUnit);
        pUnit->nCachedValueB = sub_00000001403482C0(pUnit);
    }

    return pUnit->nCachedValueA;
}

// 0x000000014034B620
int sub_000000014034B620_GetCachedValue(D2UnitStrc* pUnit)
{
#line 1792 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);

    if (pUnit->nCachedUnitType == pUnit->dwUnitType && pUnit->nCachedClassId == pUnit->dwClassId)
    {
#line 1804 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pUnit->nCachedValueB == sub_00000001403482C0(pUnit));
    }
    else
    {
        pUnit->nCachedUnitType = pUnit->dwUnitType;
        pUnit->nCachedClassId = pUnit->dwClassId;
        pUnit->nCachedValueA = sub_00000001403481E0(pUnit);
        pUnit->nCachedValueB = sub_00000001403482C0(pUnit);
    }

    return pUnit->nCachedValueB;
}

static __forceinline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetUnitXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline D2ActiveRoomStrc* UNITS_GetUnitRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        return pUnit->pDynamicPath ? PATH_GetRoom(pUnit->pDynamicPath) : nullptr;
    }
}

// 0x0000000140348B00
void UNITS_FreeCollisionPath(D2UnitStrc* pUnit)
{
    const int nCollisionMask = UNITS_GetCollisionMask(pUnit);
    const int nSizeY = sub_000000014034B620_GetCachedValue(pUnit);
    const int nSizeX = sub_000000014034B580(pUnit);
    const int nY = UNITS_GetUnitYPosition(pUnit);
    const int nX = UNITS_GetUnitXPosition(pUnit);
    sub_0000000140363660(UNITS_GetUnitRoom(pUnit), nX, nY, nSizeX, nSizeY, nCollisionMask);
}
