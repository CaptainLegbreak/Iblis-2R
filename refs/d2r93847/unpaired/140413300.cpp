// 0x0000000140413300  Source/D2Game/Player/PlrMsgCheats.cpp
// The "findaffixes" cheat handler (D2R-only): stores its argument, read as a number, in its setting.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142A9BD90;   // 0x0000000142A9BD90
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x0000000140413300
int PLRMSGCHEATS_CheatFindaffixes(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142A9BD90 = sub_00000001412DA3A4(szArgs);
    return 1;
}
