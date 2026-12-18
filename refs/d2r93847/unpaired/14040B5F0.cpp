// 0x000000014040B5F0  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): passes its argument's first digit to 0x14043EF00. Handler signature as the cheat
// table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_000000014043EF00(int nValue);   // 0x000000014043EF00

// 0x000000014040B5F0
int sub_000000014040B5F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_000000014043EF00(szArgs[0] - '0');
    return 1;
}
