#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct Path_1404120A0
{
    char unk0x00[0x70];
    D2UnitStrc* pTarget;                    // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    Path_1404120A0* pDynamicPath;           // 0x38
    char unk0x40[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
};
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void Drain(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue, unsigned char nFlag);   // 0x000000014034FC30
// iblis: differs this unit's own view of the types; same registers and sizes

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (!pUnit->pDynamicPath)
        return nullptr;
    D2UnitStrc* pTarget = pUnit->pDynamicPath->pTarget;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

// Flags the unit and passes it on with its target; 0 when it has none.
// 0x00000001404120A0
int sub_00000001404120A0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    UNITS_SetFlag(pUnit, 0x40);
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    Drain(pGame, pUnit, pTarget, 0, 1);
    return 1;
}
