// 0x000000014040B690  Source/D2Game/Player/PlrMsgCheats.cpp
// The "testtreasure" cheat handler (D2R-only): marks every item the player carries outside the inventory pages
// (flag 0x1000000, 0x14036D8F0) and gives it the player's data (0x14036DFA0). Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2PlayerDataStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
D2UnitStrc* sub_000000014038AAB0(D2UnitStrc* pItem);   // 0x000000014038AAB0
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
void sub_000000014036D8F0(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014036D8F0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void sub_000000014036DFA0(D2UnitStrc* pItem, D2PlayerDataStrc* pPlayerData);   // 0x000000014036DFA0

// 0x000000014040B690
int PLRMSGCHEATS_CheatTesttreasure(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
#line 581 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    for (D2UnitStrc* pNode = sub_0000000140388C10_GetFirstItem(UNITS_GetInventory(pPlayer, __FILE__, __LINE__)); pNode; pNode = sub_000000014038ABA0_GetNextItem(pNode))
    {
        D2UnitStrc* pItem = sub_000000014038AAB0(pNode);
        if (!ITEMS_GetInvPage(pItem))
        {
            sub_000000014036D8F0(pItem, 0x1000000, 1);
            sub_000000014036DFA0(pItem, UNITS_GetPlayerData(pPlayer));
        }
    }

    return 1;
}
