// 0x0000000140412F60  Source/D2Game/Player/PlrMsgCheats.cpp
// The "skillbonus" cheat handler (D2R-only): adds its argument, read as a number, when positive, to the player's
// unspent skill points (stat 5, newskills). Handler signature as the cheat table's other entries use it: (game,
// player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

// 0x0000000140412F60
int PLRMSGCHEATS_CheatSkillbonus(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nValue = sub_00000001412DA3A4(szArgs);
    if (nValue > 0)
    {
        sub_00000001402F34F0(pPlayer, 5, nValue, 0);
    }

    return 1;
}
