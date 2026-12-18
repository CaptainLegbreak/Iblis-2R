// Adapted from Iblis-Codex PLAYER_DropGold and D2GAME_SetStatOrResetGold (1.14d, Source/D2Game/Player/Player.cpp)
// and D2MOO (MIT).
struct D2UnitStrc;

struct D2GameStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014034A040
int UNITS_GetInventoryGoldLimit(D2UnitStrc* pUnit);   // 0x000000014034B320
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014034EF50(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014034EF50
void sub_000000014043F930(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nAmount, D2UnitStrc** ppGold, int* pCount, int nMaxCount);   // 0x000000014043F930
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80

static __forceinline void D2GAME_SetStatOrResetGold(D2UnitStrc* pUnit, int nStatId, int nValue)
{
    if (!pUnit)
    {
        return;
    }

    if (nValue < 0 || (UNITS_GetUnitType(pUnit) == 0 && nValue > UNITS_GetInventoryGoldLimit(pUnit)))
    {
        STATLIST_SetUnitStat(pUnit, nStatId, 0, 0);
    }
    else
    {
        STATLIST_SetUnitStat(pUnit, nStatId, nValue, 0);
    }
}

// 0x0000000140424D90
int PLAYER_DropGold(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnitGUID, int nValue)
{
    if (SUNIT_GetServerUnit(pGame, 0, nUnitGUID) != pUnit)
    {
        return 0;
    }

    if ((unsigned int)nValue > 0x7FFFFFFF || nValue > STATLIST_UnitGetStatValue(pUnit, 14, 0) || nValue > UNITS_GetInventoryGoldLimit(pUnit))
    {
        return 0;
    }

    const unsigned int nAmount = nValue;
    if (nAmount > 0)
    {
        D2CoordStrc tCoord;
        UNITS_GetCoords(pUnit, &tCoord);

        unsigned int nGoldValue = nAmount;
        if (nAmount > 2000000000)
        {
            nGoldValue = 2000000000;
        }

        D2UnitStrc* pGoldPiles[0x20];
        int nCount = 0;
        sub_000000014043F930(pGame, pUnit, nGoldValue, pGoldPiles, &nCount, 0x20);
        if (nCount)
        {
            for (int i = 0; i < nCount; ++i)
            {
                D2UnitStrc* pItem = pGoldPiles[i];
                if (pUnit && UNITS_GetUnitType(pUnit) == 0)
                {
                    sub_000000014034EF50(pItem, pUnit);
                }

                const int nPlayerGold = STATLIST_UnitGetStatValue(pUnit, 14, 0);
                D2GAME_SetStatOrResetGold(pUnit, 14, nPlayerGold - STATLIST_UnitGetStatValue(pItem, 14, 0));
            }
        }
    }

    return 1;
}
