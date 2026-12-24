struct D2UnitStrc;

void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0

// Sets the same value on six stats of the unit.
// 0x00000001403E1250
void sub_00000001403E1250(D2UnitStrc* pUnit, int nValue)
{
    sub_000000014020E6B0(pUnit, 0x19, nValue);
    sub_000000014020E6B0(pUnit, 0x165, nValue);
    sub_000000014020E6B0(pUnit, 0x149, nValue);
    sub_000000014020E6B0(pUnit, 0x14A, nValue);
    sub_000000014020E6B0(pUnit, 0x14B, nValue);
    sub_000000014020E6B0(pUnit, 0x14C, nValue);
}
