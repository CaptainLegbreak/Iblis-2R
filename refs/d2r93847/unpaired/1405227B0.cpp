// 0x00000001405227B0  Source/D2Game/Skills/SkillWar.cpp
// Missile/path naming and signatures follow D2MOO (MIT); layouts are x64.
#include "D2Assert.h"

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x190];
    int nCalc0;
    int nCalc1;
};

struct D2DataTables
{
    unsigned char pad0000[0x1128];
    unsigned __int64 nMissileRecords;
};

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
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

// non-original detail: the empty constructor keeps this record out of the /GS buffer area, so it sits below the
// missile parameters as in the original frame.
struct D2MissileWaveArgs
{
    D2MissileWaveArgs() {}

    int nArg0;                                       // +0x00
    unsigned int nArg1;                              // +0x04
    int nArg2;                                       // +0x08
    int nArg3;                                       // +0x0C
    int nArg4;                                       // +0x10
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nTableSet, int nSkillId); // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nTableSet); // 0x0000000140300A90
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bOn); // 0x000000014034E790
int sub_00000001403B5160(unsigned char nTableSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void sub_00000001403BF600(D2UnitStrc* pMissile, const D2MissileWaveArgs* pArgs); // 0x00000001403BF600
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY); // 0x0000000140432B70
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId); // 0x0000000140571700

template <class T, class U>
static __forceinline T NarrowMissileCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x00000001405227B0
int sub_00000001405227B0_CreateCalculatedSkillMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkillId);
    if (!pSkillsTxt)
        return 0;

    const int nMissile = sub_0000000140571700(pUnit, nSkillId);
#line 1189 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(nMissile >= 0 && nMissile < NarrowMissileCount<int>(DATATBLS_GetDataTables(pGame->nTableSet)->nMissileRecords));
    if (nMissile < 0 || nMissile >= NarrowMissileCount<int>(DATATBLS_GetDataTables(pGame->nTableSet)->nMissileRecords))
        return 0;

    int nTargetX;
    int nTargetY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY))
        return 1;

    const int nCalc0 = sub_00000001403B5160(pGame->nTableSet, pUnit, pSkillsTxt->nCalc0, nSkillId, nSkillLevel);
    const int nCalc1 = sub_00000001403B5160(pGame->nTableSet, pUnit, pSkillsTxt->nCalc1, nSkillId, nSkillLevel);

#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);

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

    int nY;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pUnit->pStaticPath->nY;
        break;
    default:
        nY = pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    D2MissileStrc tParams{};
    tParams.nY = nY;
    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    tParams.nSkillLevel = nSkillLevel;
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nX = nX;
    tParams.nSkill = nSkillId;
    tParams.nMissile = nMissile;
    tParams.nCastId = GetUnitCastId(pUnit);

    if (nCalc1 > 0)
    {
        tParams.dwFlags |= 4;
        tParams.nVelocity = 1;
    }

    if (D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &tParams))
    {
        D2MissileWaveArgs tEffect;
        tEffect.nArg1 = nCalc0;
        tEffect.nArg3 = 0;
        tEffect.nArg4 = 0;
        tEffect.nArg0 = 0;
        tEffect.nArg2 = nCalc1;
        sub_00000001403BF600(pMissile, &tEffect);
    }
    return 1;
}