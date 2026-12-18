// 0x00000001404108D0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): arms the plants cheat for the player (0x140513790). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140513790(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140513790

// 0x00000001404108D0
int PLRMSGCHEATS_CheatPlants(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_0000000140513790(pGame, pPlayer);
    return 1;
}
