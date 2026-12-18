// D2R Amazon server skill do-function 11 (SkillAma.cpp): hits the target, then fires dwCalc[0] copies of the skill's
// missile from the target away from the caster (to the point mirrored through the target). Unit X/Y getters and
// the missile parameters as in verified 0x140557510.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[1];                          // +0x190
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
    unsigned char pad0044[0x2C];
    int nInitFunc;                                      // +0x70
    int nInitArg;                                      // +0x74
    unsigned char pad0078[0x20];
};

void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0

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

// 0x00000001405562B0
int SKILLS_SrvDo011_ChargedStrike(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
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
    const int nCount = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    const int nX = UNITS_GetClientX(pTarget);
    const int nY = UNITS_GetClientY(pTarget);
    const int nTargetX = 2 * nX - UNITS_GetClientX(pUnit);
    const int nTargetY = 2 * nY - UNITS_GetClientY(pUnit);

    const int nMissile = sub_0000000140571700(pUnit, nSkillId);
#line 820 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(nMissile >= 0 && nMissile < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2MissileStrc tParams = {};
    tParams.nX = nX;
    tParams.nTargetX = nTargetX;
    tParams.nY = nY;
    tParams.nMissile = nMissile;
    tParams.nSkill = nSkillId;
    tParams.nTargetY = nTargetY;
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nInitFunc = 1;
    for (int i = 0; i < nCount; ++i)
    {
        tParams.nInitArg = i;
        sub_00000001405371A0(pGame, &tParams);
    }

    return 1;
}
