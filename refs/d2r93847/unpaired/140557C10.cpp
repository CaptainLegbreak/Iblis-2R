// 0x0000000140557C10  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo012_Strafe (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one
// arrow at the remembered target (or the next one in range), carrying dwCalc[1] as its damage bonus and, in D2R, the
// shooter's attack rating; while arrows remain the next target is picked and the animation rewound by
// skillstxt +0x1CC percent of the frames before the first event.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2AnimDataRecordStrc
{
    char _unk0x00[0x8];
    unsigned int dwFrames;                           // +0x08
    char _unk0x0C[0x4];
    unsigned char nFrameFlags[1];                    // +0x10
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
    unsigned char pad0040[0x30];
    D2AnimDataRecordStrc* pAnimData;                 // +0x70
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x18];
    unsigned int dwAuraRangeCalc;                    // +0x84
    char _unk0x88[0x108];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0x2C];
    int nScaleMax;                                   // +0x1CC
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    char _unk0x28[0x4];
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    int nLoops;                                      // +0x44
    unsigned char pad0048[0x10];
    int nToHit;                                      // +0x58
    unsigned char pad005C[0x14];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034E0C0
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int UNITS_GetWeaponClass(D2UnitStrc* pUnit);   // 0x000000014034B340
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFlags);   // 0x00000001404914E0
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

inline unsigned int UNITS_GetFramesBeforeFirstEvent(const D2UnitStrc* pUnit)
{
    const D2AnimDataRecordStrc* pAnimData = pUnit->pAnimData;
    unsigned int nFrame = 0;
    for (; nFrame < pAnimData->dwFrames; ++nFrame)
    {
        if (pAnimData->nFrameFlags[nFrame])
        {
            break;
        }
    }

    return nFrame;
}

inline int SKILLS_GetScaleMax(unsigned char nDataSet, int nSkillId)
{
    int nParam = 0;
    if (const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId))
    {
        nParam = pSkillsTxtRecord->nScaleMax;
    }

    return nParam;
}

// 0x0000000140557C10
int SKILLS_SrvDo012_Strafe(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    if (pSkill->nParam1 <= 0)
    {
        return 0;
    }

    const int nTargetGUID = pSkill->nTargetGUID;
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, nTargetGUID);
    if (!pTarget)
    {
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nRange, 3, nTargetGUID, nullptr);
    }

    if (pTarget)
    {
        UNITS_SetTargetUnit(pUnit, pTarget);
    }

    int nX = 0;
    int nY = 0;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 1;
    }

    int nMissile = pSkillsTxtRecord->wSrvMissileA;
    if (UNITS_GetWeaponClass(pUnit) != 1 && pSkillsTxtRecord->wSrvMissileB >= 0)
    {
        nMissile = pSkillsTxtRecord->wSrvMissileB;
    }

#line 898 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(nMissile >= 0 && nMissile < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    const int nDamage = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pUnit;
    missileParams.nX = UNITS_GetClientX(pUnit);
    missileParams.nY = UNITS_GetClientY(pUnit);
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissile;
    missileParams.nTargetX = nX;
    missileParams.nTargetY = nY;
    missileParams.nInitFunc = 4;
    missileParams.nInitArg = nDamage;

    const int nToHit = UNITS_GetUnitType(pUnit) == 0 ? SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel) : STATLIST_UnitGetStatValue(pUnit, 19, 0);
    if (nToHit)
    {
        missileParams.dwFlags |= 0x1000;
        missileParams.nToHit = nToHit;
    }

    sub_00000001405371A0(pGame, &missileParams);

    if (--pSkill->nParam1 <= 0)
    {
        return 0;
    }

#line 941 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2UnitStrc* pNextTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nRange, 3, pTarget ? UNITS_GetUnitId(pTarget, __FILE__, __LINE__) : -1, nullptr);
    if (pNextTarget)
    {
        pSkill->nTargetType = UNITS_GetUnitType(pNextTarget);
#line 952 "D2Game\\src\\Skills\\SkillAma.cpp"
        pSkill->nTargetGUID = UNITS_GetUnitId(pNextTarget, __FILE__, __LINE__);
        const unsigned int nFrames = UNITS_GetFramesBeforeFirstEvent(pUnit);
        D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, nFrames * (100 - SKILLS_GetScaleMax(pGame->nDataSet, nSkillId)) / 100);
    }

    return 1;
}
