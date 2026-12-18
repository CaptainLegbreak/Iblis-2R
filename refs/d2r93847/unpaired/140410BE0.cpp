// 0x0000000140410BE0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "statsup" cheat handler (D2R-only): stores its argument, read as a number, in its setting.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AA6A38;   // 0x0000000142AA6A38
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x0000000140410BE0
int PLRMSGCHEATS_CheatStatsup(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142AA6A38 = sub_00000001412DA3A4(szArgs);
    return 1;
}
