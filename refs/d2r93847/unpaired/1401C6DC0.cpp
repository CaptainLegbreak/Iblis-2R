// Item.cpp: for a unit type 2 only, changes the unit's animation mode and then sets the flag 0x14034EE20 toggles.

struct D2UnitStrc;

void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014009B660
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20

// 0x00000001401C6DC0
void sub_00000001401C6DC0(int nUnitType, D2UnitStrc* pUnit, int bSet, int nMode)
{
    if (nUnitType == 2)
    {
        UNITS_ChangeAnimMode(pUnit, nMode);
        sub_000000014034EE20(pUnit, bSet);
    }
}
