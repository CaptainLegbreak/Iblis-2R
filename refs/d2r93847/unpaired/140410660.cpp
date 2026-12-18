// 0x0000000140410660  Source/D2Game/Player/PlrMsgCheats.cpp
// The "skillpoints" cheat handler (D2R-only): reads a count from its argument and grants one skill point per count (0x140433BB0);
// refused below 1. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000140433BB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140433BB0

// 0x0000000140410660
int PLRMSGCHEATS_CheatSkillpoints(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nCount = sub_00000001412DA3A4(szArgs);
    if (nCount < 1)
    {
        return 0;
    }

    for (int i = 0; i < nCount; ++i)
    {
        sub_0000000140433BB0(pGame, pPlayer);
    }

    return 1;
}
