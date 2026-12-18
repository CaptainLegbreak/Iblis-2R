// 0x0000000140410C00  Source/D2Game/Player/PlrMsgCheats.cpp
// The "maxmissiledamage" cheat handler (D2R-only): stores its argument, read as a number, in its setting, or 0
// without one. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AA6A3C;   // 0x0000000142AA6A3C
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x0000000140410C00
int PLRMSGCHEATS_CheatMaxMissileDamage(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs && *szArgs)
    {
        g_0000000142AA6A3C = sub_00000001412DA3A4(szArgs);
        return 1;
    }

    g_0000000142AA6A3C = 0;
    return 1;
}
