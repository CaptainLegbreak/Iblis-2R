// iblis: std:c++17
// 0x000000014045F710  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 26 (Iblis-Codex MISSMODE_SrvHit26_GrimWardStart, 1.14d; D2MOO, MIT): creates the
// record's first hit sub-missile at the missile with the range of dwHitPar[0], or of the skill's first calc (at least 5).
#include "D2Assert.h"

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

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wHitSubMissile[4];                            // +0x46
    char _unk0x4E[0x22];
    int n70;                                         // +0x70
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
    int _unk0x44[6];
    int nRange;                                      // +0x5C
    int _unk0x60[2];
    int nCastId;                                     // +0x68
    int _unk0x6C[11];
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc[4];                                   // +0x190
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160

// 0x000000014045F710
int MISSMODE_SrvHit26_GrimWardStart(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 4834 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile[0] < 0)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSkillLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    int nRange = pMissilesTxtRecord->n70;
    if (nRange <= 0)
    {
        nRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        nRange = nRange < 5 ? 5 : nRange;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x8001;
    missileParams.pOwner = pOwner;
    missileParams.nMissile = pMissilesTxtRecord->wHitSubMissile[0];
    missileParams.nRange = nRange;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nCastId = GetUnitCastId(pMissile);

#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pMissile);

    int nY = 0;
    int nX;
    switch (static_cast<int>(pMissile->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pMissile->pStaticPath->nX;
        break;
    default:
        nX = pMissile->pDynamicPath ? PATH_GetXPosition(pMissile->pDynamicPath) : 0;
        break;
    }
    missileParams.nX = nX;

    switch (pMissile->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pMissile->pStaticPath->nY;
        break;
    default:
        if (pMissile->pDynamicPath)
            nY = PATH_GetYPosition(pMissile->pDynamicPath);
        break;
    }

    missileParams.nY = nY;
    sub_00000001405371A0(pGame, &missileParams);
    return 1;
}
