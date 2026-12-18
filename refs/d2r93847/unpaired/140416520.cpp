// 0x0000000140416520  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): whether a unit is neither a player (type 0), a missile (type 5) nor an object (type 2).
struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x0000000140416520
int sub_0000000140416520(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 0 || UNITS_GetUnitType(pUnit) == 5 || UNITS_GetUnitType(pUnit) == 2)
    {
        return 0;
    }

    return 1;
}
