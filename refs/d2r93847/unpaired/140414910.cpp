// 0x0000000140414910  Source/D2Game/Player/PlrMsgCheats.cpp
// The "skilltestcleanup" cheat handler (D2R-only): turns the min-missile-damage flag (0x142AAEAA8) off, then its own flag on
// when its argument, read as a number, is nonzero.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142AAEAA8;   // 0x0000000142AAEAA8
extern bool g_0000000142AAEAA9;   // 0x0000000142AAEAA9
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x0000000140414910
int PLRMSGCHEATS_CheatSkillTestCleanup(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    g_0000000142AAEAA8 = false;
    g_0000000142AAEAA9 = sub_00000001412DA3A4(szArgs) != 0;
    return 1;
}
