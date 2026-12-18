// 0x00000001402B5030  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock, client side). Sets the unit's flag at +0x124 bit 0x40, then runs the shared start routine.

struct D2UnitStrc;

void sub_000000014034E790_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
int sub_00000001402B5080_Start(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x00000001402B5080

// 0x00000001402B5030
int sub_00000001402B5030_ClientStart(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    sub_000000014034E790_SetUnitFlag40(pUnit, 1);
    sub_00000001402B5080_Start(pUnit, nSkillId, nSkillLevel);
    return 1;
}
