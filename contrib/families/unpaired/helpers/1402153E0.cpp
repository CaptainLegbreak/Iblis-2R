struct D2UnitStrc;
int sub_000000014023BB60(D2UnitStrc* pUnit);   // 0x000000014023BB60
// 93847: 0x00000001402153E0 (no function here; every other marker is this build's)
int UNITS_GetAttackRange(D2UnitStrc* pUnit)
{
    return sub_000000014023BB60(pUnit) + 4;
}
