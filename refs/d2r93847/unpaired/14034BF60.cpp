// 0x000000014034BF60  D2Common\src\Units\Units.cpp
// D2R-only: for a unit that passes 0x140348510, hands it and its 0x14034B000 unit to 0x14034F0B0. Written from the
// disassembly.

struct D2UnitStrc;

int sub_0000000140348510(D2UnitStrc* pUnit);   // 0x0000000140348510
D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000
void sub_000000014034F0B0(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014034F0B0

// 0x000000014034BF60
void sub_000000014034BF60(D2UnitStrc* pUnit)
{
    if (sub_0000000140348510(pUnit))
        sub_000000014034F0B0(pUnit, sub_000000014034B000(pUnit));
}
