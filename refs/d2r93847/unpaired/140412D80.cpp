// 0x0000000140412D80  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "nominions" entry (D2R-only): gives every item of the player's inventory that 0x14043CB70 picks
// a freshly generated 16-byte id (0x141232EE0, asserted to succeed at line 4451) through 0x14036E130; the inventory
// is asserted (line 4441). Handler signature as the cheat table's other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;

struct alignas(16) D2ItemGuidStrc
{
    unsigned char aBytes[16];
};

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
D2UnitStrc* sub_000000014038AAB0(D2UnitStrc* pItem);   // 0x000000014038AAB0
int sub_000000014043CB70(D2UnitStrc* pItem, int nArg);   // 0x000000014043CB70
bool sub_0000000141232EE0(D2ItemGuidStrc* pGuid);   // 0x0000000141232EE0
void sub_000000014036E130(D2UnitStrc* pItem, const D2ItemGuidStrc* pGuid);   // 0x000000014036E130

// 0x0000000140412D80
int PLRMSGCHEATS_CheatNominions(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
#line 4440 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
    D2_ASSERT(pInventory);

    for (D2UnitStrc* pNode = sub_0000000140388C10_GetFirstItem(pInventory); pNode; pNode = sub_000000014038ABA0_GetNextItem(pNode))
    {
        D2UnitStrc* pItem = sub_000000014038AAB0(pNode);
        if (sub_000000014043CB70(pItem, 0))
        {
            D2ItemGuidStrc tGuid;
#line 4451 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
            D2_ASSERT(sub_0000000141232EE0(&tGuid));
            const D2ItemGuidStrc tCopy = tGuid;
            sub_000000014036E130(pItem, &tCopy);
        }
    }

    return 1;
}
