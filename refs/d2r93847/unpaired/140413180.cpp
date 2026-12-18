// 0x0000000140413180  Source/D2Game/Player/PlrMsgCheats.cpp
// The "inifussanimreplay" cheat handler (D2R-only): turns its flag on when its argument, read as a number, is nonzero.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142A2CFAC;   // 0x0000000142A2CFAC
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x0000000140413180
int PLRMSGCHEATS_CheatInifussanimreplay(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142A2CFAC = sub_00000001412DA3A4(szArgs) != 0;
    return 1;
}
