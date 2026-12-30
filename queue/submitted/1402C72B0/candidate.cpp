struct D2StatListStrc;
struct StatRecord_1400DD5D0;
struct D2GameStrc;

struct D2MinionListStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    D2MinionListStrc* pAiControl;           // 0x30
};

struct D2GameStrc
{
    char _unk0x00[0x101];
    unsigned char nGameType;                // 0x101
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object under the type this unit uses
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object under the type this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_000000014023CC10(D2UnitStrc* pUnit);   // 0x000000014023CC10
void PLAYER_DropGold(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnitGUID, int nValue);   // 0x00000001402C6F90
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)
    {
        return nullptr;
    }

    D2MinionListStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl->pGame)
    {
        return nullptr;
    }
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
}

inline int UNITS_GetStashGoldLimit(D2UnitStrc* pUnit)
{
    return 2500000;
}

__forceinline void PLAYER_SetStatOrResetGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
    {
        return;
    }

    if (nValue < 0)
    {
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
        return;
    }

    if (pUnit->dwUnitType == 0)
    {
        if (nStat == 14)
        {
            if (nValue > sub_000000014023CC10(pUnit))
            {
                STATLIST_SetUnitStat(pUnit, 14, 0, 0);
                return;
            }
        }
        else if (nStat == 15)
        {
            if (nValue > UNITS_GetStashGoldLimit(pUnit))
            {
                STATLIST_SetUnitStat(pUnit, 15, 0, 0);
                return;
            }
        }
    }

    STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int IsPlayer(D2UnitStrc* pUnit) { return pUnit && UNITS_GetUnitType(pUnit) == 0; }
// Takes the gold a player loses in death: from the gold carried first, then from the stash, and drops what is left.
// After Iblis-Codex's PLAYER_ApplyDeathGoldLoss.
// 0x00000001402C72B0
void PLAYER_ApplyDeathGoldLoss(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pKiller)
{
    const int nLevel = STATLIST_UnitGetStatValue(pPlayer, 12, 0);
    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
    const int nStash = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
    const int nTotal = nStash + nGold;
    const int nPercent = nLevel < 20 ? nLevel : 20;
    const int nMinimum = nLevel * 500;
    int nLoss = nPercent * nTotal / 100;
    const int nKeep = nTotal - nLoss;

    int bPlayerKill = 0;
    if (pKiller && pKiller != pPlayer)
    {
        if (pKiller->dwUnitType == 0)
        {
            bPlayerKill = 1;
        }
        else if (pKiller->dwUnitType == 1)
        {

            D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pKiller);
            if (pOwner && UNITS_GetUnitType(pOwner) == 0)
                bPlayerKill = true;
 
        }
    }

    if (pGame->nGameType == 3)
    {
        if (nKeep < nMinimum)
        {
            nLoss = nTotal - nMinimum;
            if (nLoss < 0)
            {
                nLoss = 0;
            }
        }

        if (nLoss > nGold)
        {
            nLoss = nGold;
        }
    }

    if (bPlayerKill)
    {
        if (nLoss > nGold)
        {
            PLAYER_SetStatOrResetGold(pPlayer, 15, nStash - nLoss + nGold);
            PLAYER_SetStatOrResetGold(pPlayer, 14, nLoss);
        }

        PLAYER_DropGold(pGame, pPlayer, !pPlayer ? -1 : pPlayer->dwUnitId, nLoss);
    }
    else
    {
        if (!(nLoss > nGold))
        {
            const int nDrop = nGold - nLoss;
            PLAYER_DropGold(pGame, pPlayer, !pPlayer ? -1 : pPlayer->dwUnitId, nDrop);
        }
        else
        {
            if (pGame->nGameType != 3)
            {
                PLAYER_SetStatOrResetGold(pPlayer, 15, nStash - nLoss + nGold);
            }
        }

        PLAYER_SetStatOrResetGold(pPlayer, 14, 0);
    }

    PLAYER_SetStatOrResetGold(pPlayer, 0xAF, nLoss);
}
