// Non-original typed physical views: static coordinates are source-proven fullDWORD10/14; no claim about canonical alternate16-bit path view.
// 0x00000001404A6EC0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): WalkInRadius: steps the unit toward (or away from, inside the radius) the target, at most
// nSteps, spread over x and y in proportion to the distances, and sets the mode (path type) aimed at that point.
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;

struct AiStaticPath42D620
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
        AiStaticPath42D620* pStaticPath;                 // +0x38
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
struct Unit;
int sub_0000000140527DF0(Unit* pUnit, Unit* pOther);   // 0x00000001403BACE0
struct D2DynamicPathStrc{unsigned short p,x,p2,y;char gap[0xB7];unsigned char flag;};
inline int PATH_GetXPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->y;}
struct ModeChange;
void sub_00000001403FBBD0_InitModeEvent(D2UnitStrc* pUnit, int nMode, ModeChange* pEvent); // 0x000000014038CB80
inline D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* u){D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
inline void sub_0000000140342890(D2DynamicPathStrc* p,bool){if(p)p->flag=0;}
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x000000014038C4A0
// iblis: differs it returns int: this caller returns the result; the void declarations ignore it

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    // Actual CLIENTS coordinate source has no Unit assertion.
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if(pUnit->pDynamicPath)return PATH_GetXPosition(pUnit->pDynamicPath);return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    // Actual CLIENTS coordinate source has no Unit assertion.
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if(pUnit->pDynamicPath)return PATH_GetYPosition(pUnit->pDynamicPath);return 0;
    }
}

// 0x00000001403D5850
int sub_00000001403D5850(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nSteps, int nRadius)
{
    const int nDistance = sub_0000000140527DF0((Unit*)pUnit,(Unit*)pTarget);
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
    sub_00000001403FBBD0_InitModeEvent(pUnit, nPathType,(ModeChange*)&tEvent);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    tEvent.nX = nSignX * nStepX * nDirection + nX;
    tEvent.nY = nSignY * nStepY * nDirection + nY;
    return sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
}

