// 0x0000000140410800  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): runs the quest command 0x1405145E0 with its arguments. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001405145E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x00000001405145E0

// 0x0000000140410800
int PLRMSGCHEATS_CheatQuests(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001405145E0(pGame, pPlayer, szArgs);
    return 1;
}
