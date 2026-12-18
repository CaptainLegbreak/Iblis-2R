// 0x000000014055F8E0  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_RelocateRevivedTarget (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO (MIT):
// lifts a revived monster off the collision map, finds it a free spot, resets it to neutral and teleports it there.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2SkillStrc;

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

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MonsterModeEvent
{
    void* _unk0x00[6];
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001403636D0
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, int nStep);   // 0x0000000140362F90
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
void sub_0000000140542440(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bArg);   // 0x0000000140542440
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent);   // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue);   // 0x00000001404475C0
void sub_00000001404371E0(D2UnitStrc*);   // 0x00000001404371E0
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EF10
// iblis: differs the caller loads -1 as a full immediate next to a zeroed edx, so the owner GUID is unsigned here
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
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

// 0x000000014055F8E0
void SKILLS_RelocateRevivedTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId)
{
    const int nPattern = PATH_GetUnitCollisionPattern(pTarget);
    const int nY = UNITS_GetClientY(pTarget);
    const int nX = UNITS_GetClientX(pTarget);
    D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTarget);
    COLLISION_ResetMaskWithPattern(pTargetRoom, nX, nY, nPattern, 0x8000);
    D2CoordStrc tCoords;
    tCoords.nX = UNITS_GetClientX(pTarget);
    tCoords.nY = UNITS_GetClientY(pTarget);
    const int nSize = sub_000000014034B580(pTarget);
    D2ActiveRoomStrc* pSourceRoom = UNITS_GetRoom(pTarget);
    D2ActiveRoomStrc* pRoom = COLLISION_FindFreeSpotWithStep(pSourceRoom, &tCoords, nSize, 0x3C01, 1);
    if (!pRoom)
    {
        return;
    }

    UNITS_SetUnitFlag04(pTarget, 1);
    sub_000000014034E5A0(pTarget, 1);
    sub_000000014034EE20(pTarget, 1);
    sub_000000014034E8D0(pTarget, 1);
    sub_000000014034F010(pTarget, 1);
    sub_0000000140542440(pGame, pTarget, false);
    D2MonsterModeEvent tModeChange = {};
    sub_00000001404471E0_InitModeEvent(pTarget, 1, &tModeChange);
    sub_00000001404475C0_SetMode(pGame, &tModeChange, 1);
    sub_00000001404371E0(pTarget);
    EVENT_DeleteEvent(pGame, pTarget, 8, 0);
    if (UNITS_GetRightSkill(pTarget))
    {
        SKILLS_SetRightActiveSkill(pTarget, 0, 0xFFFFFFFF);
    }

    SUNIT_TeleportUnit(pGame, pTarget, pRoom, tCoords.nX, tCoords.nY, 0, 0);
}
