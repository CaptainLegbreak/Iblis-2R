// 0x000000014040B650  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): switches 0x14043ED50 on with "1" or off with "0"; anything else is refused.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014043ED50(int bOn);   // 0x000000014043ED50

// 0x000000014040B650
int sub_000000014040B650(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs[0] == '1')
    {
        sub_000000014043ED50(1);
        return 1;
    }

    if (szArgs[0] == '0')
    {
        sub_000000014043ED50(0);
        return 1;
    }

    return 0;
}
