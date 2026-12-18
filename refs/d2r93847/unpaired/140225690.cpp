// Without a skill target returns 0; otherwise clears the unit's extended flag 0x40000 and returns 1. Written from
// the disassembly.

struct D2UnitStrc;

D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
void UNITS_SetExtendedFlag00040000(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DF30

// 0x0000000140225690
int sub_0000000140225690(D2UnitStrc* pUnit)
{
    if (!sub_000000014009A570_GetSkillTarget(pUnit))
    {
        return 0;
    }

    UNITS_SetExtendedFlag00040000(pUnit, 0);
    return 1;
}
