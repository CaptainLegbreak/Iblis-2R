#include "D2Assert.h"
#include <cstring>

struct D2SeedStrc { unsigned nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wPad0, wX, wPad4, wY; };
struct D2StaticPathStrc { char pad00[0x10]; D2CoordStrc tCoord; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkill, nSkillLevel; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int dwAnimMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0xA8];
    int dwOwnerType, dwOwnerGUID;
    char padF0[0x34];
    unsigned dwFlags, dwFlagEx;
    int nCastId;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct Record_1400DD730 { char pad00[0x46]; short nHitSubMissile; char pad48[0x28]; int nHitPar[2]; };
struct Record_1401B7560 { char pad00[0x19C]; unsigned dwCalc4; };
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile, nX, nY, nTargetX, nTargetY, nGfxArg, nVelocity, nSkill, nSkillLevel;
    char pad44[0x24];
    int nCastId;
    char pad6C[4];
    int nInitializer;
    char pad74[0x24];
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nOffset, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
void sub_00000001403B49C0(D2GameStrc* pGame, int nCount, D2MissileStrc* pParams);   // 0x00000001403B49C0

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

__forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (!pData)
            return 0;
        return pData->nSkill;
    }
    return 0;
}

__forceinline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (!pData)
            return 0;
        return pData->nSkillLevel;
    }
    return 0;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

// Spawns the hit sub-missile in a spreading pattern; the count comes from HitPar1/HitPar2 by level, or the skill's calc.
// 0x00000001403FD730
int sub_00000001403FD730(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400DD730* pRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pRecord || pRecord->nHitSubMissile < 0 || !pMissile || !(pMissile->dwFlagEx & 0x400))
        return 1;

    D2UnitStrc* pOwner = sub_00000001403772D0(pGame, pMissile->dwOwnerType, pMissile->dwOwnerGUID);
    if (!pOwner)
        return 1;

    D2MissileStrc missileParams;
    memset(&missileParams, 0, sizeof(missileParams));
    missileParams.dwFlags = 3;
    missileParams.nSkill = MISSILE_GetSkill(pMissile);
    missileParams.nSkillLevel = MISSILE_GetLevel(pMissile);
    missileParams.nCastId = pMissile->nCastId;
    missileParams.pOwner = pOwner;
    missileParams.nX = UNITS_GetXPosition(pMissile);
    missileParams.nMissile = pRecord->nHitSubMissile;
    missileParams.nY = UNITS_GetYPosition(pMissile);
    missileParams.nInitializer = 6;

    int nCount = pRecord->nHitPar[0] + (MISSILE_GetLevel(pMissile) - 1) * pRecord->nHitPar[1];
    if (nCount <= 0)
    {
        const int nSkillId = MISSILE_GetSkill(pMissile);
        const int nSkillLevel = MISSILE_GetLevel(pMissile);
        Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nVersion, nSkillId);
        if (!pSkillsTxtRecord)
            return 1;

        nCount = sub_00000001402C1610(pGame->nVersion, pOwner, pSkillsTxtRecord->dwCalc4, nSkillId, nSkillLevel);
        if (nCount < 1)
            nCount = 1;
    }

    sub_00000001403B49C0(pGame, nCount, &missileParams);
    return 1;
}
