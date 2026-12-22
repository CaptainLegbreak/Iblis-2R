struct D2UnitStrc;
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
// 93847: 0x00000001402153E0 (no function here; every other marker is this build's)
int UNITS_GetAttackRange(D2UnitStrc* pUnit)
{
    return sub_0000000140282B00(pUnit) + 4;
}
