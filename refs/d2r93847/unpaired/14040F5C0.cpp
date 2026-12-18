// 0x000000014040F5C0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "monfreeze" cheat handler (D2R-only): turns its flag on when its argument, read as a number, is nonzero.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142AA6201;   // 0x0000000142AA6201
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x000000014040F5C0
int PLRMSGCHEATS_CheatMonfreeze(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142AA6201 = sub_00000001412DA3A4(szArgs) != 0;
    return 1;
}
