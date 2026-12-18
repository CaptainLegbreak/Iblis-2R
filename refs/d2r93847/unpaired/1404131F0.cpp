// 0x00000001404131F0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "crash" cheat handler (D2R-only): turns its flag on when its argument, read as a number, is nonzero.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_00000001422BE170;   // 0x00000001422BE170
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x00000001404131F0
int PLRMSGCHEATS_CheatCrash(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_00000001422BE170 = sub_00000001412DA3A4(szArgs) != 0;
    return 1;
}
