#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char pad00[0x70];
    D2UnitStrc* pTargetUnit;                // +0x70
};
struct D2UnitStrc
{
    unsigned int dwUnitType;                // +0x00
    char pad04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // +0x38
};
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

// 93847: 0x000000014048FE20 (no function here; every other marker is this build's)
D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}
