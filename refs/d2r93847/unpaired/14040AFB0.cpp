// 0x000000014040AFB0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): stores its argument, read as a number, in its setting when it is 1 to 120.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_000000014238CF8C;   // 0x000000014238CF8C
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x000000014040AFB0
int sub_000000014040AFB0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nValue = sub_00000001412DA3A4(szArgs);
    if (nValue >= 1 && nValue <= 120)
    {
        g_000000014238CF8C = nValue;
        return 1;
    }

    return 0;
}
