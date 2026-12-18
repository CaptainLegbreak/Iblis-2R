// 0x000000014046D8F0  Source/D2Game/Items/ItemMode.cpp
// D2R-only (advanced stash): finds the first item of a class in a unit's inventory; the unit must carry state 0xD1
// (asserted, line 3582).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860

// 0x000000014046D8F0
D2UnitStrc* sub_000000014046D8F0(D2UnitStrc* pUnit, int nClassId)
{
#line 3582 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(STATES_CheckState(pUnit, 0xD1));

#line 3584 "D2Game\\src\\Items\\ItemMode.cpp"
    for (D2UnitStrc* pItem = sub_0000000140388C10_GetFirstItem(UNITS_GetInventory(pUnit, __FILE__, __LINE__)); pItem; pItem = sub_000000014038ABA0_GetNextItem(pItem))
    {
#line 3587 "D2Game\\src\\Items\\ItemMode.cpp"
        if (nClassId == UNITS_GetUnitClassId(pItem, __FILE__, __LINE__))
        {
            return pItem;
        }
    }

    return nullptr;
}
