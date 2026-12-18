// 0x00000001404249F0  PLAYER_IsBusy (Iblis-Codex Player.cpp, 1.14d 0x00535060): interacting or holding an item
// on the cursor. D2R reads the inventory through UNITS_GetInventory and drops the player data's busy flag.
// mxl2012-d2r: "player busy: nonzero blocks skill use (item on the cursor, trade)".
// iblis: std:c++17

struct D2UnitStrc;
struct D2InventoryStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int SUNIT_GetInteractInfo(D2UnitStrc* pUnit, int* pUnitType, int* pUnitGUID);   // 0x0000000140490050
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70

// 0x00000001404249F0
int PLAYER_IsBusy(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
    {
        return 0;
    }

    int nUnitType;
    int nUnitGUID;
    if (SUNIT_GetInteractInfo(pUnit, &nUnitType, &nUnitGUID))
    {
        return 1;
    }

    if (INVENTORY_GetCursorItem(UNITS_GetInventory(pUnit, "D2Game\\src\\Player\\Player.cpp", 407)))
    {
        return 1;
    }

    return 0;
}
