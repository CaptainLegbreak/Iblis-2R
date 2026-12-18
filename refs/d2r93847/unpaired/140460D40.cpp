// 0x0000000140460D40  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 45 (Iblis-Codex MISSMODE_SrvHit45_LightningTrailingJavelin): creates a pattern of
// the record's first hit sub-missile (count +0x70) at the missile; with +0x74 set the sub-missiles get init function
// 6. Body adapted from Iblis-Codex.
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
    short wHitSubMissile[4];                         // +0x46
    char _unk0x4E[0x22];
    int n70;                                         // +0x70
    int n74;                                         // +0x74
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
    unsigned char pad006c[0x4];
    int nInitFunc;                                     // +0x70
    unsigned char pad0074[0x24];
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
void sub_0000000140435C90(D2GameStrc* pGame, int nCount, D2MissileStrc* pParams);   // 0x0000000140435C90

// 0x0000000140460D40
int MISSMODE_SrvHit45_LightningTrailingJavelin(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5485 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile[0] < 0 || pMissilesTxtRecord->n70 <= 0)
    {
        return 1;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 3;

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
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
    missileParams.nMissile = pMissilesTxtRecord->wHitSubMissile[0];
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);

    if (pMissilesTxtRecord->n74)
    {
        missileParams.nInitFunc = 6;
    }

    sub_0000000140435C90(pGame, pMissilesTxtRecord->n70, &missileParams);
    return 1;
}
