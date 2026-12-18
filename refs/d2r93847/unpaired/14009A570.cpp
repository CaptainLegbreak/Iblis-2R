// 0x000000014009A570  Source/D2Client/Unit/CUnit.cpp
// The client's twin of SKILLS_GetTargetUnit: refresh the unit's target, then read it from its path.

struct D2UnitStrc;
struct D2DynamicPathStrc;

void sub_00000001400FBD10(D2UnitStrc* pUnit);   // 0x00000001400FBD10
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pDynamicPath);   // 0x0000000140341A40

// 0x000000014009A570
D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit)
{
    sub_00000001400FBD10(pUnit);
    return PATH_GetTargetUnit(sub_000000014034AE80(pUnit));
}
