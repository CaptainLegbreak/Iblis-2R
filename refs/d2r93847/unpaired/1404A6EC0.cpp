// 0x00000001404A6EC0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): WalkInRadius: steps the unit toward (or away from, inside the radius) the target, at most
// nSteps, spread over x and y in proportion to the distances, and sets the mode (path type) aimed at that point.
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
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

extern "C" int __cdecl abs(int nValue);
int sub_0000000140596720(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140596720
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890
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

// 0x00000001404A6EC0
int sub_00000001404A6EC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nSteps, int nRadius)
{
    const int nDistance = sub_0000000140596720(pUnit, pTarget);
    const int nDirection = nDistance < nRadius ? -1 : 1;
    int nMove = abs(nDistance - nRadius);
    if (nMove > nSteps)
    {
        nMove = nSteps;
    }

    const int nTargetX = UNITS_GetXPosition(pTarget);
    const int nTargetY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    int nStepX = 0;
    int nStepY = 0;
    const int nDiffX = abs(nTargetX - nX);
    const int nDiffY = abs(nTargetY - nY);
    const int nSum = nDiffX + nDiffY;
    const int nDivisor = nSum >= nMove ? nSum : nMove;
    if (nDivisor > 0)
    {
        nStepX = nDiffX * nMove / nDivisor;
        nStepY = nDiffY * nMove / nDivisor;
        while (nStepX + nStepY < nMove)
        {
            ++nStepX;
            ++nStepY;
        }
    }

    int nSignX = nTargetX > nX;
    if (nTargetX < nX)
    {
        nSignX = -1;
    }

    int nSignY = nTargetY > nY;
    if (nTargetY < nY)
    {
        nSignY = -1;
    }

    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, nPathType, &tEvent);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    tEvent.nX = nSignX * nStepX * nDirection + nX;
    tEvent.nY = nSignY * nStepY * nDirection + nY;
    return sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
}
