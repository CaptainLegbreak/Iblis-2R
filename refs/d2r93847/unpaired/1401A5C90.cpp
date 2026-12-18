// Monster.cpp: whether the monster has the type flag 0x40 (0x14038E870); false for no unit or a non-monster. Written
// from the disassembly.

struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870

// 0x00000001401A5C90
int sub_00000001401A5C90(D2UnitStrc* pUnit)
{
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
        return sub_000000014038E870_CheckTypeFlag(pUnit, 0x40);
    return 0;
}
