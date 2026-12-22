// Moves the unit (mode 2) to the point nDistance away from its target, on the line from the target to the unit; 0 when they touch.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2UnitStaticPathStrc* pStaticPath;  // 0x38
    };
};

struct SlotState_1403E5120
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pOwner;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    long long nUnk20;                       // 0x20
    long long nUnk28;                       // 0x28
};

int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, SlotState_1403E5120* pEvent);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, SlotState_1403E5120* pEvent, int nValue);   // 0x00000001403E4A40
// iblis: differs the same object under the type this unit uses

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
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
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

// 0x000000014042D870
int sub_000000014042D870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, D2UnitStrc* pTarget, int nDistance)
{
    const int nEdgeDistance = UNITS_GetDistanceToOtherUnit(pUnit, pTarget);
    D2CoordStrc tTarget;
    tTarget.nX = UNITS_GetXPosition(pTarget);
    tTarget.nY = UNITS_GetYPosition(pTarget);
    if (nEdgeDistance)
    {
        const int nOffsetX = (UNITS_GetXPosition(pUnit) - tTarget.nX) * nDistance / nEdgeDistance;
        const int nUnitY = UNITS_GetYPosition(pUnit);
        SlotState_1403E5120 tEvent;
        sub_00000001403E5120(pUnit, 2, &tEvent);
        tEvent.nX = nOffsetX + tTarget.nX;
        tEvent.nY = (nUnitY - tTarget.nY) * nDistance / nEdgeDistance + tTarget.nY;
        return sub_00000001403E4A40(pGame, &tEvent, 1);
    }

    return 0;
}
