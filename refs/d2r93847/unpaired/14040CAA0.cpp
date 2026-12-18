// 0x000000014040CAA0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): spawns every weapon (0x140512E20). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140512E20(D2GameStrc* pGame);   // 0x0000000140512E20

// 0x000000014040CAA0
int PLRMSGCHEATS_CheatSpawnallweapons(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_0000000140512E20(pGame);
    return 1;
}
