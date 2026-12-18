struct D2UnitStrc;

void UNITS_SetExtendedFlag00040000(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DF30
void sub_000000014034E920(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E920

// 0x0000000140219D00
void sub_0000000140219D00(D2UnitStrc* pUnit)
{
    UNITS_SetExtendedFlag00040000(pUnit, 1);
    sub_000000014034E920(pUnit, 1);
}
