// 0x0000000140557510  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo014_LightningStrike (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT):
// hits the target, then sends the skill's missile from it to the next unit in range (dwCalc[0]), the bolt lasting
// dwCalc[1] frames. D2R hands the new missile to the skill-missile hook (0x1404640F0) with the caster's target.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[2];                          // +0x190
};

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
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

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001404640F0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, bool bArg, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001404640F0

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

// 0x0000000140557510
int SKILLS_SrvDo014_LightningStrike(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
#line 1095 "D2Game\\src\\Skills\\SkillAma.cpp"
    const int nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    D2UnitStrc* pNextTarget = sub_00000001404331D0(pGame, pUnit, UNITS_GetClientX(pTarget), UNITS_GetClientY(pTarget), nRange, 3, nTargetGUID, nullptr);
    if (!pNextTarget)
    {
        return 0;
    }

    const int nMissile = sub_0000000140571700(pUnit, nSkillId);
#line 1102 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(nMissile >= 0 && nMissile < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    const int nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x20;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pTarget;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    tParams.nTargetX = UNITS_GetClientX(pNextTarget);
    tParams.nTargetY = UNITS_GetClientY(pNextTarget);
    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &tParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nDuration);
        sub_00000001404640F0(pUnit, &pMissile, true, SKILLS_GetTargetUnit(pGame, pUnit), nullptr, 0);
    }

    return 1;
}
