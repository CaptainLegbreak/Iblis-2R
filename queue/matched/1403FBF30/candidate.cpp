#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int dwPosX; int dwPosY; };
struct D2UnitStrc
{
    int dwUnitType;
    char pad04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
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
    char pad44[0x24];
    int castId;                 // 0x68
    char pad6C[0x2C];
};

// The argument block a unit search hands to each unit it finds: one missile per unit, up to nMaxCount.
struct D2MissileSpreadArgsStrc
{
    D2UnitStrc* pOwner;         // 0x00
    D2UnitStrc* pOrigin;        // 0x08
    D2UnitStrc* pExclude;       // 0x10
    int nSkill;                 // 0x18
    int nSkillLevel;            // 0x1C
    int nCastId;                // 0x20
    int nMaxCount;              // 0x24
    int nMissile;               // 0x28
};
struct D2MissileSpreadContextStrc
{
    D2GameStrc* pGame;                  // 0x00
    char pad08[8];
    int nCount;                         // 0x10
    D2MissileSpreadArgsStrc* pArgs;     // 0x18
};

D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790
void sub_00000001403F97C0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, bool bArg, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001403F97C0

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

// Unit-search callback: one missile at each unit found (at the owner when the unit is the excluded one), up to nMaxCount.
// A sibling of 0x1403FB900; the missile parameter block here is 0x98 bytes (an 0xA0 block makes the compiler call memset).
// 0x00000001403FBF30
int sub_00000001403FBF30(D2MissileSpreadContextStrc* pContext, D2UnitStrc* pUnit)
{
    D2MissileSpreadArgsStrc* pArgs = pContext->pArgs;
    if (pArgs->nMaxCount > 0 && pContext->nCount >= pArgs->nMaxCount)
        return 0;

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x20;
    D2UnitStrc* pOwner = pArgs->pOwner;
    missileParams.pOwner = pOwner;
    missileParams.pOrigin = pArgs->pOrigin;
    missileParams.nSkill = pArgs->nSkill;
    missileParams.nSkillLevel = pArgs->nSkillLevel;
    missileParams.castId = pArgs->nCastId;
    missileParams.nMissile = pArgs->nMissile;

    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    if (pUnit == pArgs->pExclude)
    {
        nX = UNITS_GetX(pOwner);
        nY = UNITS_GetY(pOwner);
        pUnit = pArgs->pOwner;
    }
    missileParams.nTargetX = nX;
    missileParams.nTargetY = nY;
    missileParams.pTarget = pUnit;

    D2UnitStrc* pMissile = Create(pContext->pGame, &missileParams);
    if (pMissile)
        sub_00000001403F97C0(pArgs->pOwner, &pMissile, true, pUnit, nullptr, 0);
    return 1;
}
