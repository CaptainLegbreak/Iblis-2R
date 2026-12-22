struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead);   // 0x0000000140294290

// 0x00000001400752F0
int sub_00000001400752F0(void* unused, void* p)
{
    return sub_0000000140294290((D2UnitStrc*)p, 0) != 0;
}
