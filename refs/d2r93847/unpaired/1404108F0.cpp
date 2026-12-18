// 0x00000001404108F0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "video" cheat handler (D2R-only): runs 0x1405109F0, on unless the argument starts with '0'.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001405109F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int bOn);   // 0x00000001405109F0

// 0x00000001404108F0
int PLRMSGCHEATS_CheatVideo(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_00000001405109F0(pGame, pPlayer, szArgs[0] != '0');
    return 1;
}
