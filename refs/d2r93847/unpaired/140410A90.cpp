// 0x0000000140410A90  Source/D2Game/Player/PlrMsgCheats.cpp
// The "speedup" cheat handler (D2R-only): with "1" or "0" sets both speed flags and switches 0x140419E60 on or off;
// anything else is refused. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142AA6A69;   // 0x0000000142AA6A69
extern bool g_0000000142AA6A6A;   // 0x0000000142AA6A6A
void sub_0000000140419E60(int bOn);   // 0x0000000140419E60

// 0x0000000140410A90
int PLRMSGCHEATS_CheatSpeedup(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs[0] == '1')
    {
        g_0000000142AA6A69 = true;
        g_0000000142AA6A6A = true;
    }

    if (szArgs[0] == '0')
    {
        g_0000000142AA6A69 = false;
        g_0000000142AA6A6A = false;
    }

    if (szArgs[0] == '1')
    {
        sub_0000000140419E60(1);
        return 1;
    }

    if (szArgs[0] == '0')
    {
        sub_0000000140419E60(0);
        return 1;
    }

    return 0;
}
