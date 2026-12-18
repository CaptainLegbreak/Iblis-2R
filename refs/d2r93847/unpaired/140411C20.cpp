// 0x0000000140411C20  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): runs 0x1404402F0 for the player. Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404402F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404402F0

// 0x0000000140411C20
int PLRMSGCHEATS_CheatQuestfx(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001404402F0(pGame, pPlayer);
    return 1;
}
