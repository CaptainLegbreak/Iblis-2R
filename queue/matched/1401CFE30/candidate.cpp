struct D2UnitStrc;
struct Room_140076480;
struct Unit_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead);   // 0x0000000140294290

// 0x00000001401CFE30
int sub_00000001401CFE30(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = ((D2UnitStrc*)sub_0000000140076480((Unit_140076480*)pUnit));
    if (pTarget && sub_0000000140294290((D2UnitStrc*)pTarget, 0))
        return 1;
    return 0;
}
