// 0x000000014040AF60  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): adds its argument, read as a number, to the player's gold (stat 13).
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10

// 0x000000014040AF60
int sub_000000014040AF60(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int nGold = sub_00000001412DA3A4(szArgs);
    nGold += STATLIST_GetUnitBaseStat(pPlayer, 13, 0);
    STATLIST_SetUnitStat(pPlayer, 13, nGold, 0);
    return 1;
}
