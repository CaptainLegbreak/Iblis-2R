// 0x00000001404130D0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "diabloclone" cheat handler (D2R-only): stores its argument, read as a number, as the Diablo Clone setting.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AA6A74;   // 0x0000000142AA6A74
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x00000001404130D0
int PLRMSGCHEATS_CheatDiabloclone(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142AA6A74 = sub_00000001412DA3A4(szArgs);
    return 1;
}
