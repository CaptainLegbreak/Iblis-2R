// 0x0000000140410740  Source/D2Game/Player/PlrMsgCheats.cpp
// The "load" cheat handler (D2R-only): needs an argument, then runs 0x14041AB50 with it.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014041AB50(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x000000014041AB50

// 0x0000000140410740
int PLRMSGCHEATS_CheatLoad(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (*szArgs)
    {
        sub_000000014041AB50(pGame, pPlayer, szArgs);
        return 1;
    }

    return 0;
}
