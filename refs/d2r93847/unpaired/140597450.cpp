struct D2UnitStrc;

int sub_00000001405437B0(D2UnitStrc* pUnit);   // 0x00000001405437B0

// 0x0000000140597450
int sub_0000000140597450(D2UnitStrc* pUnit)
{
    const int nValue = sub_00000001405437B0(pUnit);
    return nValue == 3 || nValue == 19;
}
