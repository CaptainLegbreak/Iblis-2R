#include "D2Assert.h"

struct D2UnitStrc;

struct Path_140362FD0
{
    char pad00[0x70];
    D2UnitStrc* pTargetUnit;                           // +0x70
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    char pad04[0x38 - 0x04];
    Path_140362FD0* pDynamicPath;                      // +0x38
    char pad40[0x124 - 0x40];
    unsigned int dwFlagEx;                             // +0x124
};

struct D2GameStrc;

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
bool sub_000000014034FC30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
// iblis: differs this caller stores the result

inline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (!pUnit->pDynamicPath)
        return nullptr;
    D2UnitStrc* pTarget = pUnit->pDynamicPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// Marks the unit and hits its current target; reports whether there was one, and the hit's result through pResult.
// 0x0000000140362FD0
int sub_0000000140362FD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, bool* pResult)
{
    *pResult = false;
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    *pResult = sub_000000014034FC30(pGame, pUnit, pTarget, 0, true);
    return 1;
}
