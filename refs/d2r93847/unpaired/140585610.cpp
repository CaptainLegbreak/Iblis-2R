// 0x0000000140585610  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo141_BaalCorpseExplode (1.14d 0x005D2E80, SkillAss.cpp). D2R's effect block
// has 8-byte pointers and three more zeroed ints before the callback; the linear param (skills.txt +0x1C8/+0x1CC)
// is inlined.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x000[0x1C8];
    int nScaleMin;                                    // +0x1C8
    int nScaleMax;                                    // +0x1CC
};

struct D2EffectStrc
{
    unsigned int nFlags;                             // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    int nSkillId;                                    // +0x10
    int nX;                                          // +0x14
    int nY;                                          // +0x18
    int nParam;                                      // +0x1C
    int nSkillLevel;                                 // +0x20
    int nCallbackParam;                              // +0x24
    int nUnk0x28;                                    // +0x28
    int nUnk0x2C;                                    // +0x2C
    int (*pfAreaEffect)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int);   // +0x30
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140585050(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillLevel, int nUnused);   // 0x0000000140585050
void sub_0000000140434960(D2GameStrc* pGame, D2EffectStrc* pEffect);   // 0x0000000140434960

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

static __forceinline int SKILLS_GetScaledParam(const D2SkillsTxt* pSkillsTxtRecord, int nSkillLevel)
{
    if (!pSkillsTxtRecord || nSkillLevel <= 0)
    {
        return 0;
    }

    return pSkillsTxtRecord->nScaleMin + (nSkillLevel - 1) * pSkillsTxtRecord->nScaleMax;
}

// 0x0000000140585610
int sub_0000000140585610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2EffectStrc effect = {};
    effect.nFlags = 0x3002;
    effect.nX = UNITS_GetClientX(pUnit);
    effect.nY = UNITS_GetClientY(pUnit);
    effect.pUnit = pUnit;
    effect.nSkillId = 285;
    effect.nSkillLevel = nSkillLevel;
    effect.pfAreaEffect = sub_0000000140585050;
    effect.nParam = SKILLS_GetScaledParam(SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId), nSkillLevel);
    sub_0000000140434960(pGame, &effect);
    return 1;
}
