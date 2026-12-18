// Puts a monster back on the ground collision layer. From Iblis-Codex's AITHINK_TryRestoreGroundCollision
// (AiThink.cpp); D2R sets the unit flags through setters and reads positions through CmnAccess (line 1738).
#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

void sub_000000014034DB10(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
void sub_0000000140363CF0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140363CF0
void PATH_SetUnitCollisionPattern(D2UnitStrc* pUnit, int nCollisionPattern);   // 0x0000000140342720
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140342740(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140342740
void sub_00000001404A6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6E50

static __forceinline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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

// 0x00000001405BAFB0
int AITHINK_TryRestoreGroundCollision(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014034DB10(pUnit, 1);
    sub_000000014034E5A0(pUnit, 1);
    sub_000000014034EE20(pUnit, 1);
    if (PATH_GetUnitCollisionPattern(pUnit) == 1)
    {
        return 0;
    }

    const int nY = UNITS_GetUnitYPosition(pUnit);
    const int nX = UNITS_GetUnitXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!SUNIT_TeleportUnit(pGame, pUnit, pRoom, nX, nY, 0, 0))
    {
        return 0;
    }

    const int nNewY = UNITS_GetUnitYPosition(pUnit);
    const int nNewX = UNITS_GetUnitXPosition(pUnit);
    D2ActiveRoomStrc* pNewRoom = UNITS_GetRoom(pUnit);
    sub_0000000140363CF0(pNewRoom, nNewX, nNewY, 1, 0x100);
    PATH_SetUnitCollisionPattern(pUnit, 1);
    sub_0000000140342740(sub_000000014034AE80(pUnit), 0x3C01);
    sub_00000001404A6E50(pGame, pUnit, 12);
    return 1;
}
