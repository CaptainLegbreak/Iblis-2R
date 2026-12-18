// 0x000000014045EC20  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit20_LightningFury (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// (MIT): the fury's hit sends its sub-missile at the units around the hit, through an aura iteration made as the
// owner with the missile's cast id; returns 3.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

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

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wHitSubMissile[4];                         // +0x46
    char _unk0x4E[0x22];
    int dwHitPar[3];                                 // +0x70
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    char _unk0x74[0x10];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x108];
    unsigned int dwCalc[4];                          // +0x190
};

// What the fury's aura callback gets for every unit in range.
struct D2HitFunc22ParamStrc
{
    D2UnitStrc* pOwner;                              // +0x00
    D2UnitStrc* pOrigin;                             // +0x08
    int nSkillId;                                    // +0x10
    int nLevel;                                      // +0x14
    int nCastId;                                     // +0x18
    int nParam;                                      // +0x1C
    int nHitSubMissile;                              // +0x20
};

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine);   // 0x00000001404327D0
int sub_0000000140464FE0(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);   // 0x0000000140464FE0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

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

// 0x000000014045EC20
int MISSMODE_SrvHit20_LightningFury(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, "D2Game\\src\\Missiles\\MissMode.cpp", 4495));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile[0] < 0)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    const int nX = UNITS_GetClientX(pMissile);
    const int nY = UNITS_GetClientY(pMissile);
    int nAuraRange = pMissilesTxtRecord->dwHitPar[0];
    if (nAuraRange <= 0)
    {
        nAuraRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nLevel);
        if (nAuraRange < 1)
        {
            nAuraRange = 1;
        }
    }

    int nParam = pMissilesTxtRecord->dwHitPar[1];
    if (nParam <= 0)
    {
        nParam = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], nSkillId, nLevel);
        if (nParam < 1)
        {
            nParam = 1;
        }
    }

    int nAuraFilter = pSkillsTxtRecord->dwAuraFilter;
    if (!nAuraFilter)
    {
        nAuraFilter = 0xA783;
    }

    D2HitFunc22ParamStrc params;
    params.pOwner = pOwner;
    params.pOrigin = pMissile;
    params.nSkillId = nSkillId;
    params.nLevel = nLevel;
    params.nCastId = GetUnitCastId(pMissile);
    params.nParam = nParam;
    params.nHitSubMissile = pMissilesTxtRecord->wHitSubMissile[0];
    if (!sub_0000000140432C40(pGame, pOwner, pSkillsTxtRecord, nSkillId, nLevel))
    {
        const int nPreviousCastId = GetUnitCastId(pOwner);
        sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
        SKILLS_IterateAuraTargets(pGame, pOwner, nX, nY, nAuraRange, nAuraFilter, sub_0000000140464FE0, reinterpret_cast<const D2WarlockDamagePayload*>(&params), 1, "D2Game\\src\\Missiles\\MissMode.cpp", 4547);
        sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
    }

    return 3;
}
