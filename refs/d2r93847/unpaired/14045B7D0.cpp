// 0x000000014045B7D0  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 34 (Iblis-Codex MISSMODE_SrvDo34_BaalTauntControl, 1.14d; D2MOO, MIT): after
// dwParam[0] frames the control missile reseeds itself from its x, picks one of its sub-missiles and fires it
// whenever the frame count divides by that sub-missile's period; then it runs the cloud do function.
#include "D2Assert.h"

struct D2DynamicPathStrc;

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

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
    char _unk0x40[0x1C];
    int dwParam[4];                                  // +0x5C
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
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006C[0x2C];
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0
int sub_0000000140458060(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140458060

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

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

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
        {
            return SEED_RollRandomNumber(pSeed) % nMax;
        }
        else
        {
            return SEED_RollRandomNumber(pSeed) & (nMax - 1);
        }
    }

    return 0;
}

// 0x000000014045B7D0
int MISSMODE_SrvDo34_BaalTauntControl(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2979 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int nFrames = MISSILE_GetFramesElapsed(pMissile);
    int nCounter = 0;
    do
    {
        if (pMissilesTxtRecord->wSubMissile[nCounter] < 0 || pMissilesTxtRecord->dwParam[nCounter + 1] <= 0)
        {
            break;
        }

        ++nCounter;
    }
    while (nCounter < 3);

    if (nCounter <= 0)
    {
        return 2;
    }

    if (nFrames < pMissilesTxtRecord->dwParam[0])
    {
        return sub_0000000140458060(pGame, pMissile);
    }

    sub_0000000140367110(UNITS_GetSeed(pMissile), UNITS_GetClientX(pMissile));
    const int nIndex = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pMissile), nCounter);
    if (nFrames % pMissilesTxtRecord->dwParam[nIndex + 1])
    {
        return sub_0000000140458060(pGame, pMissile);
    }

    D2MissileStrc missileParams = {};
    missileParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
    missileParams.pOrigin = pMissile;
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);
    missileParams.nMissile = pMissilesTxtRecord->wSubMissile[nIndex];
    D2UnitStrc* pSubMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pSubMissile)
    {
        sub_00000001404639A0(pGame, pSubMissile, 0, 1);
    }

    return sub_0000000140458060(pGame, pMissile);
}
