#include "D2Assert.h"

struct D2DrlgLevelStrc { char pad00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char pad00[0x90]; D2DrlgLevelStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };
struct D2PathTargetInfoStrc { char pad00[0x14]; unsigned dwFlags; };
struct D2PathTargetStrc { char pad00[0x18]; D2PathTargetInfoStrc* pInfo; };
struct D2PathOwnerStrc { char pad00[0x100]; D2PathTargetStrc* pTarget; };
struct D2DynamicPathStrc
{
    char pad00[0x40];
    D2PathOwnerStrc* pUnit;
    char pad48[4];
    int nPathType;
    char pad50[0x50];
    int bCollisionValid;
    char padA4[4];
    int nMaxVelocity;
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    char pad10[0x28];
    D2DynamicPathStrc* pDynamicPath;
    char pad40[0xE4];
    unsigned dwFlagEx, secondaryFlags;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct Record_1400DD730 { char pad00[0x5C]; int nHitPar5C; };

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_00000001403EFA10(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403EFA10
void sub_00000001403F4790(void* pUnused, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403F4790
// iblis: differs the first argument is never read before Place stores the point there; nothing is passed
int sub_00000001404026F0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001404026F0
int sub_0000000140404DA0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int bExpire);   // 0x0000000140404DA0
// iblis: differs its result is used by other missile functions

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int DRLG_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
}

// non-original: a one-member struct by value, for the register order.
template <typename T_> struct Hold_140402880 { T_ p; };

// Homes in on the target the missile picks; stops at the target, or ends where the target is a town or (with HitPar) dead.
// 0x0000000140402880
int sub_0000000140402880(D2GameStrc* pGame, Hold_140402880<D2UnitStrc*> p_pMissile)
{
    D2UnitStrc* pMissile = p_pMissile.p;
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    const int nHitPar = pMissilesTxtRecord->nHitPar5C;
    D2UnitStrc* pTarget = sub_00000001403EFA10(pGame, pMissile);
    if (!pTarget)
    {
        if (nHitPar > 0)
        {
            sub_0000000140404DA0(pGame, pMissile, nullptr, 1);
            return 2;
        }
    }
    else
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        if (!pRoom || DRLG_IsTownLevel(pRoom->pDrlgRoom->pLevel->nLevelId))
            return 2;

        if (nHitPar > 0 && SUNIT_IsDead(pTarget))
        {
            sub_0000000140404DA0(pGame, pMissile, nullptr, 1);
            return 2;
        }

        sub_00000001403F4790(nullptr, pMissile, pTarget);
        D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
        if (pPath)
        {
            D2PathOwnerStrc* pUnit = pPath->pUnit;
            if (!pUnit || !pUnit->pTarget || !pUnit->pTarget->pInfo || !(pUnit->pTarget->pInfo->dwFlags & 0x1000))
            {
                if (pPath->bCollisionValid)
                    pPath->nPathType = 15;
                pPath->bCollisionValid = 0;
                pPath->nMaxVelocity = 0;
            }
        }
    }

    return sub_00000001404026F0(pGame, pMissile);
}
