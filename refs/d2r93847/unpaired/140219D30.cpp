// PlrSkills.cpp: clears extended flag 0x40000 and runs 0x14034E920 with 0 on the unit.

struct D2UnitStrc;

void UNITS_SetExtendedFlag00040000(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DF30
void sub_000000014034E920(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E920

// 0x0000000140219D30
void sub_0000000140219D30(D2UnitStrc* pUnit)
{
    UNITS_SetExtendedFlag00040000(pUnit, 0);
    sub_000000014034E920(pUnit, 0);
}
