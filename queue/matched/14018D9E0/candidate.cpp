struct D2UnitStrc;
struct Room_14006C8A0;
struct Unit_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0

// 0x000000014018D9E0
int sub_000000014018D9E0(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = ((D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)pUnit));
    if (pTarget && sub_000000014024D2D0((D2UnitStrc*)pTarget, 0))
        return 1;
    return 0;
}
