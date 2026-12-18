// Forwards to 0x14034B000 (tail call).

struct D2UnitStrc;

D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000

// 0x00000001404242B0
D2UnitStrc* sub_00000001404242B0(D2UnitStrc* pUnit)
{
    return sub_000000014034B000(pUnit);
}
