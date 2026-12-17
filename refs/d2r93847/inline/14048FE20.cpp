// 0x000000014048FE20  Source/D2Game/Unit/SUnit.cpp
// Adapted from D2MOO SUNIT_GetTargetUnit (1.14d 0x00553540); D2R reads the path through an accessor.

struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc;

void sub_0000000140491B50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491B50
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pDynamicPath);   // 0x0000000140341A40

// 0x000000014048FE20
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140491B50(pGame, pUnit);
    D2UnitStrc* pTargetUnit = PATH_GetTargetUnit(sub_000000014034AE80(pUnit));
    return pTargetUnit == pUnit ? nullptr : pTargetUnit;
}
