#include "D2Assert.h"

struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int dwPosX; int dwPosY; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkill; short nSkillLevel; char pad10[0x20]; int nTargetGUID; };
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    int dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;    // 0x10
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType;                     // 0xE8
    int nOwnerId;                       // 0xEC
    char padF0[0x38];
    unsigned secondaryFlags;            // 0x128
    char pad12C[0x2C];
    D2UnitStrc* pListNext;              // 0x158
};
struct Record_1401B7560 { char pad00[0x194]; unsigned dwRangeCalc; char pad198[0x34]; int nParam; };

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
void sub_00000001404156A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg4, int nArg5, int nParam);   // 0x00000001404156A0

static __forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

static __forceinline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

static __forceinline int MISSILE_GetTargetGUID(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
        {
            int* pField = &pData->nTargetGUID;
            if (pField)
                return *pField;
        }
    }
    return 0;
}

static __forceinline D2UnitStrc* UNITS_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

static __forceinline D2UnitStrc* SUNIT_GetMissile(D2GameStrc* pGame, int nGUID)
{
    D2UnitStrc** ppList = sub_0000000140377260(3, pGame, nGUID);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nGUID)
            return pUnit;
    }
    return nullptr;
}

static __forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

static __forceinline int SKILLS_GetParam(unsigned char nVersion, int nSkill)
{
    int nParam = 0;
    sub_000000014006CD90(nVersion, nSkill);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkill);
    if (pSkillsTxt)
        nParam = pSkillsTxt->nParam;
    return nParam;
}

// 0x00000001403FC9C0
int sub_00000001403FC9C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    int nSkill = MISSILE_GetSkill(pMissile);
    int nLevel = MISSILE_GetLevel(pMissile);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nVersion, nSkill);
    if (!pSkillsTxt)
        return 1;

    D2UnitStrc* pOwner = UNITS_GetOwner(pGame, pMissile);
    if (!pOwner || !pTarget || pTarget->dwUnitType != 1)
        return 1;

    D2UnitStrc* pLinked = SUNIT_GetMissile(pGame, MISSILE_GetTargetGUID(pMissile));
    if (!pLinked)
        return 1;

    int nRange = sub_00000001402C1610(pGame->nVersion, pOwner, pSkillsTxt->dwRangeCalc, nSkill, nLevel);
    int nDiffY = UNITS_GetY(pTarget) - UNITS_GetY(pLinked);
    int nDiffX = UNITS_GetX(pTarget) - UNITS_GetX(pLinked);
    if (nDiffY * nDiffY + nDiffX * nDiffX < nRange * nRange)
        sub_00000001404156A0(pGame, pLinked, pTarget, 0, 0, SKILLS_GetParam(pGame->nVersion, nSkill));
    return 1;
}
