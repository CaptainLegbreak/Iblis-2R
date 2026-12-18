// 0x0000000140416500  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): whether a unit is an item (unit type 4), as an int.
struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x0000000140416500
int sub_0000000140416500(D2UnitStrc* pUnit)
{
    return UNITS_GetUnitType(pUnit) == 4;
}
