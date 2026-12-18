// 0x000000014040CFF0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "objectgroup" cheat handler (D2R-only): passes its argument, read as a number, to 0x140510870 when it is 31 to
// 127. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000140510870(unsigned char nGroup);   // 0x0000000140510870

// 0x000000014040CFF0
int PLRMSGCHEATS_CheatObjectgroup(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nGroup = sub_00000001412DA3A4(szArgs);
    if (nGroup >= 31 && nGroup <= 127)
    {
        sub_0000000140510870((unsigned char)nGroup);
        return 1;
    }

    return 0;
}
