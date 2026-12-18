// 0x0000000140413210  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): runs 0x1409E3E70 for the player. Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001409E3E70(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001409E3E70

// 0x0000000140413210
int PLRMSGCHEATS_CheatVersion(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001409E3E70(pGame, pPlayer);
    return 1;
}
