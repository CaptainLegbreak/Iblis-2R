// 0x000000014040AF40  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): calls 0x14064FC00. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014064FC00();   // 0x000000014064FC00

// 0x000000014040AF40
int sub_000000014040AF40(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_000000014064FC00();
    return 1;
}
