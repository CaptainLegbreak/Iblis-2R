// 0x000000014040F580  Source/D2Game/Player/PlrMsgCheats.cpp
// The "mongod" cheat handler (D2R-only): switches 0x140419E60 on with "1" or off with "0"; anything else is refused.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140419E60(int bOn);   // 0x0000000140419E60

// 0x000000014040F580
int PLRMSGCHEATS_CheatMongod(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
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
