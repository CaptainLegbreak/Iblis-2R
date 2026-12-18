// 0x00000001404A8170  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): moves the unit (mode 2) to the point at the given distance from the target along the line
// to the unit (the offset scaled by distance / their edge distance, 0x140324FC0); 0 when they touch.
#include "D2Assert.h"

struct D2GameStrc;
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

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
// iblis: differs it returns int: this caller returns the result; the void declarations ignore it

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

// 0x00000001404A8170
int sub_00000001404A8170(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, D2UnitStrc* pTarget, int nDistance)
{
    const int nEdgeDistance = DRLG_UnitEdgeDistance(pUnit, pTarget);
    struct { int nTargetY; int nTargetX; } tLocals;
    tLocals.nTargetX = UNITS_GetXPosition(pTarget);
    tLocals.nTargetY = UNITS_GetYPosition(pTarget);
    if (nEdgeDistance)
    {
        const int nOffsetX = (UNITS_GetXPosition(pUnit) - tLocals.nTargetX) * nDistance / nEdgeDistance;
        const int nUnitY = UNITS_GetYPosition(pUnit);
        D2MonsterModeEvent tEvent;
        sub_00000001404471E0_InitModeEvent(pUnit, 2, &tEvent);
        tEvent.nX = nOffsetX + tLocals.nTargetX;
        tEvent.nY = (nUnitY - tLocals.nTargetY) * nDistance / nEdgeDistance + tLocals.nTargetY;
        D2MonsterModeEvent* const tArg2 = &tEvent;
        return sub_00000001404475C0_SetMode(pGame, tArg2, 1);
    }

    return 0;
}
