// 0x0000000140097580  D2Client\src\Unit\CUnit.cpp
// D2R-only: a player's value from 0x1401365C0; 0xFFFF for no unit or any other unit type. Written from the
// disassembly.

struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001401365C0(D2UnitStrc* pPlayer);   // 0x00000001401365C0

// 0x0000000140097580
int sub_0000000140097580(D2UnitStrc* pUnit)
{
    if (pUnit && UNITS_GetUnitType(pUnit) == 0)
        return sub_00000001401365C0(pUnit);

    return 0xFFFF;
}
