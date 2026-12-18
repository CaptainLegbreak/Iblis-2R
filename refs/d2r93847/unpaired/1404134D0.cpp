// 0x00000001404134D0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "setmana" cheat handler (D2R-only): sets the player's mana (stat 8) to its argument, read as a number,
// clamped to 0 and the max 0x1402F4E20 reports. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
int sub_00000001402F4E20(D2UnitStrc* pUnit); // 0x00000001402F4E20

// 0x00000001404134D0
int PLRMSGCHEATS_CheatSetmana(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nMax = sub_00000001402F4E20(pPlayer);
    int nValue = sub_00000001412DA3A4(szArgs) << 8;
    if (nValue < 0)
    {
        nValue = 0;
    }
    else if (nValue > nMax)
    {
        nValue = nMax;
    }

    STATLIST_SetUnitStat(pPlayer, 8, nValue, 0);
    return 1;
}
