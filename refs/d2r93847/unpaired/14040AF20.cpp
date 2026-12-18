// 0x000000014040AF20  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): toggles a client debug panel (0x1401D3620). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001401D3620();   // 0x00000001401D3620

// 0x000000014040AF20
int sub_000000014040AF20(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001401D3620();
    return 1;
}
