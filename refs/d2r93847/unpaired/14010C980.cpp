// npcmenu.cpp: closes the menu (0x14010DE80) and sets the 0x14034EE20 flag on the monster (unit type 1) with the
// given id.

struct D2UnitStrc;

void sub_000000014010DE80(int nValue);   // 0x000000014010DE80
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20

// 0x000000014010C980
void sub_000000014010C980(int nUnitId)
{
    sub_000000014010DE80(nUnitId);
    D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(nUnitId, 1);
    if (pUnit)
    {
        sub_000000014034EE20(pUnit, 1);
    }
}
