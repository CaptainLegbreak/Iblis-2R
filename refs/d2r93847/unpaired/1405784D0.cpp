// Brings a dead unit back. Shape from Iblis-Codex's SKILLS_ResurrectUnit; D2R sets the unit flags through
// its setters and reads the position through CmnAccess's X/Y accessors (line 1738).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2MonsterRegionStrc;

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

struct D2GameStrc
{
    char _unk0x00[0x1D0];
    D2MonsterRegionStrc* pMonReg;                    // +0x1D0
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F7D10
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void sub_000000014034DB10(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
void sub_0000000140542440(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bArg);   // 0x0000000140542440
void sub_00000001405095E0(D2MonsterRegionStrc* pMonReg, D2UnitStrc* pUnit);   // 0x00000001405095E0
void QUESTS_AttachLevelChainRecord(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int bDebug);   // 0x00000001405142C0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140342670(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140342670
void sub_00000001403429B0(D2UnitStrc* pUnit);   // 0x00000001403429B0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
void sub_0000000140363CF0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140363CF0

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

// 0x00000001405784D0
int SKILLS_ResurrectUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    STATLIST_SetUnitStat(pUnit, 6, STATLIST_UnitGetStatValue(pUnit, 7, 0), 0);
    sub_000000014034EE20(pUnit, 1);
    sub_000000014034DB10(pUnit, 1);
    sub_000000014034E5A0(pUnit, 1);

    if (UNITS_GetUnitType(pUnit) == 1)
    {
        sub_000000014034E8D0(pUnit, 1);
        sub_000000014034F010(pUnit, 1);
        sub_0000000140542440(pGame, pUnit, false);
        sub_00000001405095E0(pGame->pMonReg, pUnit);
        QUESTS_AttachLevelChainRecord(pGame, pUnit, pRoom, 0);
        sub_0000000140342670(sub_000000014034AE80(pUnit), 0x100);
        sub_00000001403429B0(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetUnitYPosition(pUnit);
        const int nX = UNITS_GetUnitXPosition(pUnit);
        sub_0000000140363CF0(pRoom, nX, nY, nPattern, 0x100);
    }
    else
    {
        sub_0000000140342670(sub_000000014034AE80(pUnit), 0x80);
        sub_00000001403429B0(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetUnitYPosition(pUnit);
        const int nX = UNITS_GetUnitXPosition(pUnit);
        sub_0000000140363CF0(pRoom, nX, nY, nPattern, 0x80);
    }

    return 1;
}
