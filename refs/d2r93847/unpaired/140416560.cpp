// 0x0000000140416560  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): whether a unit is a dead monster (unit type 1 and 0x14034C2C0's dead test).
struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0

// 0x0000000140416560
int sub_0000000140416560(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 1 && sub_000000014034C2C0(pUnit))
    {
        return 1;
    }

    return 0;
}
