// 0x00000001404103F0  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "object" entry (D2R-only): identifies (0x14046E8C0) every item of the player's inventory whose
// node kind (0x14038A930) is 1 or 3; the inventory is asserted (line 4422). Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
D2UnitStrc* sub_000000014038AAB0(D2UnitStrc* pItem);   // 0x000000014038AAB0
int sub_000000014038A930(D2UnitStrc* pNode);   // 0x000000014038A930
void sub_000000014046E8C0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nArg);   // 0x000000014046E8C0

// 0x00000001404103F0
int PLRMSGCHEATS_CheatObject(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
#line 4421 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
    D2_ASSERT(pInventory);

    for (D2UnitStrc* pNode = sub_0000000140388C10_GetFirstItem(pInventory); pNode; pNode = sub_000000014038ABA0_GetNextItem(pNode))
    {
        D2UnitStrc* pItem = sub_000000014038AAB0(pNode);
        if (sub_000000014038A930(pNode) == 1 || sub_000000014038A930(pNode) == 3)
        {
            sub_000000014046E8C0(pGame, pPlayer, pItem, 0);
        }
    }

    return 1;
}
