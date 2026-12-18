// 0x0000000140190D40  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether a target is in reach: its position (CmnAccess.h's inline accessors,
// asserts at lines 1738 and 1706) passes 0x14033A870 for the unit, and its distance (0x140325140) is below the unit's
// reach (0x140348650) plus the controller's extra range (+0x1910).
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

struct TargetingController
{
    char _unk0x0000[0x1910];
    int nExtraRange;                                 // +0x1910
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int sub_000000014033A870(int nX, int nY, D2UnitStrc* pUnit, int nArg);   // 0x000000014033A870
int sub_0000000140325140(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140325140
int sub_0000000140348650(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg, int* pReach); // 0x0000000140348650
// iblis: differs the fourth argument is an out parameter (the reach): this caller passes the address of a local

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

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140190D40
bool sub_0000000140190D40(TargetingController* pController, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetClientY(pTarget);
    if (sub_000000014033A870(UNITS_GetClientX(pTarget), nY, pUnit, 1))
    {
        const int nExtraRange = pController->nExtraRange;
        const int nDistance = sub_0000000140325140(pUnit, pTarget);
        int nReach = 0;
        sub_0000000140348650(pUnit, pTarget, 0, &nReach);
        return nDistance < nReach + nExtraRange;
    }

    return false;
}
