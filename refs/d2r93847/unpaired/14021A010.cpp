// PlrSkills.cpp: puts the unit in mode 1, sets flag 0x80000000 (0x14034E190) and runs 0x1403429B0. Written from the
// disassembly.

struct D2UnitStrc;

void UNITMODE_SetUnitMode(D2UnitStrc* pUnit, int nMode);   // 0x00000001400F9860
void sub_000000014034E190(D2UnitStrc*, unsigned int, int);   // 0x000000014034E190
void sub_00000001403429B0(D2UnitStrc* pUnit);   // 0x00000001403429B0

// 0x000000014021A010
void sub_000000014021A010(D2UnitStrc* pUnit)
{
    UNITMODE_SetUnitMode(pUnit, 1);
    sub_000000014034E190(pUnit, 0x80000000, 1);
    sub_00000001403429B0(pUnit);
}
