// 0x000000014034B320  Source/D2Common/Units/Units.cpp
// UNITS_GetInventoryGoldLimit, after D2MOO (source/D2Common/src/Units/Units.cpp, MIT): 10000 gold per level.

struct D2UnitStrc;

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020

// 0x000000014034B320
int UNITS_GetInventoryGoldLimit(D2UnitStrc* pUnit)
{
    return 10000 * STATLIST_UnitGetStatValue(pUnit, 12, 0);
}
