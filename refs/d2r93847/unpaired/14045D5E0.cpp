// Adapted from Iblis-Codex MISSMODE_SrvHit12_ChainLightning_LightningStrike (1.14d, Source/D2Game/MISSILES/MissMode.cpp)
// iblis: std:c++17
// and D2MOO (MIT): the bolt jumps to the next target in range (found under the missile's cast id) and carries the
// remaining jumps on; D2R also hands the new bolt to the chain's damage falloff.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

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

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wHitSubMissile[1];                         // +0x46
    char _unk0x48[0x28];
    int dwHitPar[3];                                 // +0x70
    char _unk0x7C[0x54];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
};

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    unsigned int dwAuraRangeCalc;                    // +0x84
    char _unk0x88[0x108];
    unsigned int dwCalc[4];                          // +0x190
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
    int _unk0x48[5];
    int nRange;                                      // +0x5C
    int _unk0x60[2];
    int nCastId;                                     // +0x68
    int _unk0x6C;
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nMissileId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001404640F0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, bool bArg, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001404640F0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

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


// 0x000000014045D5E0
int MISSMODE_SrvHit12_ChainLightning_LightningStrike(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 3899 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 3;
    }

    if (!pUnit)
    {
        return 3;
    }

    const unsigned int nParam = sub_00000001403BC0A0(pMissile);
    if (nParam <= 1)
    {
        return 3;
    }

    const int nX = UNITS_GetClientX(pMissile);
    const int nY = UNITS_GetClientY(pMissile);

    int nRange = pMissilesTxtRecord->dwHitPar[0];
    if (nRange <= 0)
    {
        const int nSkillId = sub_00000001403BC450(pMissile);
        const int nLevel = sub_00000001403BB470(pMissile);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxtRecord)
        {
            return 3;
        }

        nRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nLevel);
        if (nRange < 1)
        {
            nRange = 1;
        }
    }

    const int nPreviousCastId = GetUnitCastId(pOwner);
    sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
#line 3936 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2UnitStrc* pNext = sub_00000001404331D0(pGame, pOwner, nX, nY, nRange, 0x88583, UNITS_GetUnitId(pUnit, __FILE__, __LINE__), nullptr);
    sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
    if (!pNext || pNext == pUnit)
    {
        return 3;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pOwner;
    missileParams.pTarget = pNext;
#line 3949 "D2Game\\src\\Missiles\\MissMode.cpp"
    missileParams.nMissile = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    missileParams.nX = nX;
    missileParams.nY = nY;
    missileParams.nTargetX = UNITS_GetClientX(pNext);
    missileParams.nTargetY = UNITS_GetClientY(pNext);
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);

    D2UnitStrc* pSubMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pSubMissile)
    {
        sub_00000001403BD8A0(pSubMissile, nParam - 1);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, missileParams.nSkill);
        const int nValue = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], missileParams.nSkill, missileParams.nSkillLevel);
        sub_00000001404640F0(pOwner, &pSubMissile, true, pNext, pUnit, static_cast<short>(nValue - nParam + 1));
    }

    return 3;
}
