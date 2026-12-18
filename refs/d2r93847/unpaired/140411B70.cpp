// 0x0000000140411B70  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): runs 0x14049B550 for the player. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014049B550(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014049B550

// 0x0000000140411B70
int PLRMSGCHEATS_CheatExpansion(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_000000014049B550(pGame, pPlayer);
    return 1;
}
