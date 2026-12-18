// 0x00000001402B5A30  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock, client side). Only for units with flag 0x20000000: keeps the value 0x14034FD50 gives, and
// gives it back to the unit (0x14034E790) when 0x140220140 succeeds.

struct D2UnitStrc;

int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int sub_000000014034FD50_GetValue(D2UnitStrc* pUnit);   // 0x000000014034FD50
int sub_0000000140220140_Start(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140220140
void sub_000000014034E790_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790

// 0x00000001402B5A30
int sub_00000001402B5A30_ClientStart(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014034FB00_TestFlag(pUnit, 0x20000000))
    {
        return 1;
    }

    const int nValue = sub_000000014034FD50_GetValue(pUnit);
    if (!sub_0000000140220140_Start(pUnit, nSkillId, nSkillLevel))
    {
        return 0;
    }

    sub_000000014034E790_SetUnitFlag40(pUnit, nValue);
    return 1;
}
