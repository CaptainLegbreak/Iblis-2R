// 0x000000014040D080  Source/D2Game/Player/PlrMsgCheats.cpp
// The "spawngoldpiles" cheat handler (D2R-only): adds its argument, read as a number, to the player's gold (stat
// 14) when the new amount is not negative and, for a player, within the inventory gold limit; otherwise empties it.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetInventoryGoldLimit(D2UnitStrc* pUnit);   // 0x000000014034B320
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10

// 0x000000014040D080
int PLRMSGCHEATS_CheatSpawngoldpiles(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nGold = sub_00000001412DA3A4(szArgs);
    if (pPlayer)
    {
        const int nTotal = STATLIST_UnitGetStatValue(pPlayer, 14, 0) + nGold;
        if (nTotal >= 0 && (UNITS_GetUnitType(pPlayer) != 0 || nTotal <= UNITS_GetInventoryGoldLimit(pPlayer)))
        {
            sub_00000001402F34F0(pPlayer, 14, nGold, 0);
        }
        else
        {
            STATLIST_SetUnitStat(pPlayer, 14, 0, 0);
        }
    }

    return 1;
}
