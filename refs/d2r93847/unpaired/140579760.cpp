// 0x0000000140579760  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo105_DesertTurret (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// the turret fires dwCalc[0] missiles in a fan across the direction of its target, two subtiles apart. D2R asserts
// the missile row and counts the table through Fog's NarrowCast.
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

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    char _unk0x6A[0x126];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;      // +0x1128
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
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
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

// 0x0000000140579760
int SKILLS_SrvDo105_DesertTurret(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 2010 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    int nTargetX;
    int nTargetY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY))
    {
        return 0;
    }

    const int nX = UNITS_GetClientX(pUnit);
    const int nY = UNITS_GetClientY(pUnit);
    int nOffsetX = nTargetX - nX;
    int nOffsetY = nTargetY - nY;
    if (!nOffsetX && !nOffsetY)
    {
        return 0;
    }

    int nBaseX = 0;
    int nBaseY = 0;
    if (nOffsetX < 0 && nOffsetY < 0)
    {
        nBaseX = 2;
        nBaseY = -2;
    }
    else if (nOffsetX == 0 && nOffsetY < 0)
    {
        nBaseX = 2;
    }
    else if (nOffsetX > 0 && nOffsetY < 0)
    {
        nBaseX = 2;
        nBaseY = 2;
    }
    else if (nOffsetX > 0 && nOffsetY == 0)
    {
        nBaseY = 2;
    }
    else if (nOffsetX > 0 && nOffsetY > 0)
    {
        nBaseX = -2;
        nBaseY = 2;
    }
    else if (nOffsetX == 0 && nOffsetY > 0)
    {
        nBaseX = -2;
    }
    else if (nOffsetX < 0 && nOffsetY > 0)
    {
        nBaseX = -2;
        nBaseY = -2;
    }
    else if (nOffsetX < 0 && nOffsetY == 0)
    {
        nBaseY = -2;
    }

    const int nSubMissiles = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    nOffsetX -= nSubMissiles / 2 * nBaseX;
    nOffsetY -= nSubMissiles / 2 * nBaseY;

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 3;
    for (int i = 0; i < nSubMissiles; ++i)
    {
        missileParams.pOwner = pUnit;
        missileParams.nTargetX = nOffsetX;
        missileParams.nTargetY = nOffsetY;
        missileParams.nX = nX + nOffsetX / 6;
        missileParams.nY = nY + nOffsetX / 6;
        missileParams.nSkillLevel = nSkillLevel;
        missileParams.nMissile = nMissileId;
        sub_00000001405371A0(pGame, &missileParams);
        nOffsetX += nBaseX;
        nOffsetY += nBaseY;
    }

    return 1;
}
