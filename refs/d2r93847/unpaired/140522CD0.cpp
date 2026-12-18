// 0x0000000140522CD0  Source/D2Game/Skills/SkillWar.cpp
// Missile and path field names and PATH signatures follow D2MOO (MIT); layout is x64.
#include "D2Assert.h"

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nTableSet;
};
struct D2SkillsTxt;
struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x54];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nTableSet, int nSkillId); // 0x0000000140097790
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn); // 0x000000014034E790
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY); // 0x0000000140432B70
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId); // 0x0000000140571700

// 0x0000000140522CD0
int sub_0000000140522CD0_CreateSkillMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkillId))
        return 0;

    const int nMissile = sub_0000000140571700(pUnit, nSkillId);
    if (nMissile <= 0)
        return 0;

    int nTargetX;
    int nTargetY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY))
        return 0;

    sub_000000014034E790(pUnit, 1);

    D2MissileStrc tParams{};
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;

#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);

    int nY = 0;
    int nX;
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pUnit->pStaticPath->nX;
        break;
    default:
        nX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
        break;
    }
    tParams.nX = nX;

    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pUnit->pStaticPath->nY;
        break;
    default:
        if (pUnit->pDynamicPath)
            nY = PATH_GetYPosition(pUnit->pDynamicPath);
        break;
    }

    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    tParams.nY = nY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    if (!sub_00000001405371A0(pGame, &tParams))
        return 0;
    return 1;
}