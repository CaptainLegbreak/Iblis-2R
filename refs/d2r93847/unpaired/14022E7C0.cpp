// 0x000000014022E7C0  Source/D2Client/UI/SkillsBar.cpp
// Adapted from Iblis-Codex's SKILLSBAR_ResetLeapCollision (1.14d).

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
};

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int PATH_GetFootprintCollisionMask(D2DynamicPathStrc* pPath);   // 0x0000000140341860
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001403636D0
void CUNIT_SetUnitPosition(D2UnitStrc* pUnit, int nX, int nY, int nArg);   // 0x000000014009BF00
void SKILLSBAR_EndLeapPath(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140230DA0

static __forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }

    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static __forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }

    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x000000014022E7C0
void SKILLSBAR_ResetLeapCollision(D2UnitStrc* pUnit)
{
    const int nFootprint = PATH_GetFootprintCollisionMask(sub_000000014034AE80(pUnit));
    const int nMask = UNITS_GetUnitType(pUnit) == 1 ? 0x100 : 0x80;
    if (nFootprint == nMask)
    {
        return;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    const int nX = pSkill ? pSkill->nParam1 : CLIENTS_GetUnitX(pUnit);
    const int nY = pSkill ? pSkill->nParam2 : CLIENTS_GetUnitY(pUnit);
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    COLLISION_ResetMaskWithPattern(pRoom, nX, nY, nPattern, nMask);
    CUNIT_SetUnitPosition(pUnit, nX, nY, 0);
    SKILLSBAR_EndLeapPath(pUnit, nX, nY);
}
