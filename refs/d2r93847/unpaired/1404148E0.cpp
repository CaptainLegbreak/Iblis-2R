// 0x00000001404148E0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "minmissiledamage" cheat handler (D2R-only): turns its flag on when its argument, read as a number, is nonzero, and the
// skill-test cleanup flag (0x142AAEAA9) off.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142AAEAA8;   // 0x0000000142AAEAA8
extern bool g_0000000142AAEAA9;   // 0x0000000142AAEAA9
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x00000001404148E0
int PLRMSGCHEATS_CheatMinMissileDamage(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nValue = sub_00000001412DA3A4(szArgs);
    g_0000000142AAEAA9 = false;
    g_0000000142AAEAA8 = nValue != 0;
    return 1;
}
