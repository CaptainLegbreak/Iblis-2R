// 0x00000001404106C0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): resets the player's stats (0x1404360F0). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404360F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404360F0

// 0x00000001404106C0
int PLRMSGCHEATS_CheatResetstats(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001404360F0(pGame, pPlayer);
    return 1;
}
