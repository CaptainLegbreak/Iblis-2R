// 0x000000014040F600  Source/D2Game/Player/PlrMsgCheats.cpp
// The "rain" cheat handler (D2R-only): sets the rain level to its argument, read as a number, clamped to 0..3, or
// toggles it between off and 1 without one. Handler signature as the cheat table's other entries use it: (game,
// player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AAEAA0;   // 0x0000000142AAEAA0
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x000000014040F600
int PLRMSGCHEATS_CheatRain(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs && *szArgs)
    {
        int nLevel = sub_00000001412DA3A4(szArgs);
        if (nLevel < 0)
        {
            nLevel = 0;
        }
        else if (nLevel > 3)
        {
            nLevel = 3;
        }

        g_0000000142AAEAA0 = nLevel;
        return 1;
    }

    g_0000000142AAEAA0 = g_0000000142AAEAA0 == 0;
    return 1;
}
