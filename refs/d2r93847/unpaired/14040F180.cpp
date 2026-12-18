// 0x000000014040F180  Source/D2Game/Player/PlrMsgCheats.cpp
// The "hiqualityitemsonly" cheat handler (D2R-only): switches 0x14043EDC0 on with "1" or off with "0"; anything else is refused.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014043EDC0(int bOn);   // 0x000000014043EDC0

// 0x000000014040F180
int PLRMSGCHEATS_CheatHiqualityitemsonly(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs[0] == '1')
    {
        sub_000000014043EDC0(1);
        return 1;
    }

    if (szArgs[0] == '0')
    {
        sub_000000014043EDC0(0);
        return 1;
    }

    return 0;
}
