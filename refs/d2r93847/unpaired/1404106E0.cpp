// 0x00000001404106E0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): maxes the player's skills (0x14052DDF0). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014052DDF0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014052DDF0

// 0x00000001404106E0
int PLRMSGCHEATS_CheatSkillmax(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_000000014052DDF0(pGame, pPlayer);
    return 1;
}
