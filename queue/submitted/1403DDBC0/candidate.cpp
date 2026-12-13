struct D2UnitStrc;

void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0

// Sets the same value on six stats of the unit.
// 0x00000001403DDBC0
void sub_00000001403DDBC0(D2UnitStrc* pUnit, int nValue)
{
    sub_00000001402544F0(pUnit, 0x19, nValue);
    sub_00000001402544F0(pUnit, 0x165, nValue);
    sub_00000001402544F0(pUnit, 0x149, nValue);
    sub_00000001402544F0(pUnit, 0x14A, nValue);
    sub_00000001402544F0(pUnit, 0x14B, nValue);
    sub_00000001402544F0(pUnit, 0x14C, nValue);
}
