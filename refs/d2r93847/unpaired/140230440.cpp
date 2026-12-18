// True when the unit's skill target passes sub_000000014033A5C0.
struct D2UnitStrc;

D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
int sub_000000014033A5C0(D2UnitStrc* pUnit);   // 0x000000014033A5C0

// 0x0000000140230440
int sub_0000000140230440(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = sub_000000014009A570_GetSkillTarget(pUnit);
    if (pTarget && sub_000000014033A5C0(pTarget))
    {
        return 1;
    }

    return 0;
}
