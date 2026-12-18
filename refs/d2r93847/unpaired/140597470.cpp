struct D2UnitStrc;

int sub_00000001403502A0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x00000001403502A0

// 0x0000000140597470
int sub_0000000140597470(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    return sub_00000001403502A0(pUnit, pTarget, 4) == 0;
}
