struct D2UnitStrc;
D2UnitStrc* sub_0000000140076480(D2UnitStrc* pUnit); // 0x0000000140076480
int sub_0000000140294290(void* p, int n);   // 0x0000000140294290

// 0x00000001401CFE30
int sub_00000001401CFE30(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = sub_0000000140076480(pUnit);
    if (pTarget && sub_0000000140294290(pTarget, 0))
        return 1;
    return 0;
}
