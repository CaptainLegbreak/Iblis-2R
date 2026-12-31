// iblis: std:c++17
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;
struct D2StatStrc
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct D2StatsArrayStrc
{
    D2StatStrc* pStat;                      // 0x00
    unsigned long long nStatCount;          // 0x08
};
struct StatList
{
    char p00[0x1C];
    int flags;                              // 0x1C
    char p20[0x10];
    D2StatsArrayStrc tStats;                // 0x30
    char p40[0x60];
    D2UnitStrc* pOwner;                     // 0xA0
};
struct StatRecord
{
    char p00[0x5];
    unsigned char nFlags;                   // 0x05
    char p06[0xE];
    unsigned char nShift;                   // 0x14
    char p15[0x13];
    int nMinimum;                           // 0x28
};
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x22];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundTarget;               // 0x0B8
    char p0C0[0x64];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2ClientStrc
{
    char p000[0x26C];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char p274[0x4];
    D2UnitStrc* pPlayer;                    // 0x278
    char p280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char p2B8[0x228];
    unsigned int dwFlags;                   // 0x4E0
    char p4E4[0x144];
    D2ClientStrc* pListNext;                    // 0x628
};
struct IGameInformation
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void UpdatePlayer(unsigned short nGameId, const char* szName, unsigned short nClassId, unsigned short nLevel);
};
struct D2GameStrc
{
    char p00000[0x8];
    unsigned short nServerToken;            // 0x00008
    char p0000A[0xF8];
    unsigned char nPlayerLevel;             // 0x00102
    char p00103[0x3];
    unsigned char nItemsTxtVersion;         // 0x00106
    char p00107[0x17A01];
    IGameInformation* pInformation;         // 0x17B08
};
struct D2CharStatsTxt
{
    char p00[0x3F];
    unsigned char nLifePerLevel;            // 0x3F
    unsigned char nStaminaPerLevel;         // 0x40
    unsigned char nManaPerLevel;            // 0x41
    char p42[0xA];
    signed char nStatPerLevel;              // 0x4C
    signed char nSkillsPerLevel;            // 0x4D
    char p4E[0x82];
};
struct D2DataTablesStrc
{
    char p0000[0x1240];
    D2CharStatsTxt* pCharStatsTxt;          // 0x1240
    unsigned long long nCharStatsTxtCount;  // 0x1248
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
static __declspec(noinline) D2StatStrc* sub_000000014020B870(D2StatsArrayStrc* pStats, int nKey);
static __declspec(noinline) int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void STATLIST_AddStat(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_00000001401FBEB0(unsigned char nVersion, unsigned int nClassId, unsigned int nExperience);   // 0x00000001401FBEB0
unsigned int sub_00000001401FBE40(unsigned char nVersion, int nClassId, int nLevel);   // 0x00000001401FBE40
void sub_00000001402D4290(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402D4290
void ITEMMODE_RecalcEquippedItemStates(D2GameStrc* pGame, D2UnitStrc* pUnit, int a3);   // 0x00000001402D2280
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
const char* sub_000000014023AB20(D2UnitStrc* pUnit);   // 0x000000014023AB20
// iblis: differs returns the name as text, which this caller passes on
void sub_000000014035FD50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014035FD50
// iblis: differs the callback with the types of the iterator that calls it
void sub_000000014032D800(D2GameStrc* pGame, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
struct D2StatIncreaseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};
void sub_000000014006E4A0(char* pEvent, const void* pArg);   // 0x000000014006E4A0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

// the two bodies below are matched on their own; they stand here because the caller keeps what it read across the call, which the original's
// compiler only does when it sees that the callee writes no memory
inline D2StatStrc* STATLIST_LowerBound(D2StatStrc* pFirst, D2StatStrc* pLast, int nKey)
{
    while (pFirst != pLast)
    {
        D2StatStrc* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

inline int STATLIST_FindStatIndex(D2StatsArrayStrc* pStats, int nKey)
{
    D2StatStrc* pFirst = STATLIST_LowerBound(pStats->pStat, pStats->pStat + pStats->nStatCount, nKey);
    if (pFirst != pStats->pStat + pStats->nStatCount && pFirst->nKey == nKey)
        return (int)(pFirst - pStats->pStat);
    return -1;
}

// 0x000000014020B870
static D2StatStrc* sub_000000014020B870(D2StatsArrayStrc* pStats, int nKey)
{
    const int nIndex = STATLIST_FindStatIndex(pStats, nKey);
    return nIndex >= 0 ? pStats->pStat + nIndex : nullptr;
}

// 0x000000014020BB00
static int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord)
{
    D2StatStrc* pStat = sub_000000014020B870(&pStatList->tStats, nKey);
    if (!pStat)
        return 0;
    int nValue = pStat->nValue;
    if (pRecord && (pRecord->nFlags & 2) && pStatList->flags < 0)
    {
        D2UnitStrc* pStatOwner = pStatList->pOwner;
        D2UnitStrc*& pOwner = pStatOwner;
        if (UNITS_GetUnitType(pOwner) == 0 || UNITS_GetUnitType(pOwner) == 1)
        {
            if (nValue < pRecord->nMinimum)
                nValue = pRecord->nMinimum << pRecord->nShift;
        }
    }
    return nValue;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    return sub_000000014020BB00(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2CharStatsTxt* DATATBLS_GetCharStatsTxtRecord(unsigned char nVersion, int nClassId)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nClassId < 0 || (unsigned long long)nClassId >= pTables->nCharStatsTxtCount)
        return nullptr;
    return &pTables->pCharStatsTxt[nClassId];
}

inline void PLAYERSTATS_AddStat(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!nValue)
        return;
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->tableIndex, pUnit->stats, nStat, nValue, 0);
    if (nValue > 0)
    {
        D2StatIncreaseStrc tArg = { pUnit, nStat, nValue };
        sub_000000014006E4A0((char*)sub_0000000140244490() + 0x5C8, &tArg);
    }
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundTarget = pTarget;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline void UNITS_RefreshInventory(D2UnitStrc* pUnit, int bRefresh)
{
    if (bRefresh)
        sub_0000000140262540(pUnit);
    if (pUnit)
    {
        if (!bRefresh)
        {
            pUnit->secondaryFlags &= ~1u;
            return;
        }
        pUnit->secondaryFlags |= 1;
    }
    if (bRefresh && pUnit && pUnit->dwUnitType == 0)
        pUnit->secondaryFlags |= 2;
}

// PLAYERSTATS_LevelUp (1.14d 0x00570420): raises the level to what the experience is worth, then life, mana and stamina, the points to spend, and
// tells the game's list of players.
// 0x000000014035FD60
void sub_000000014035FD60(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2GameStrc*& rGame = pGame;
    const int nClassId = UNITS_GetClassId(pUnit);
    const int nOldLevel = STATLIST_GetUnitBaseStat(pUnit, 12, 0);
    const int nLevel = sub_00000001401FBEB0(rGame->nItemsTxtVersion, nClassId, STATLIST_UnitGetStatValue(pUnit, 13, 0));
    STATLIST_SetUnitStat(pUnit, 12, nLevel, 0);
    STATLIST_SetUnitStat(pUnit, 30, sub_00000001401FBE40(rGame->nItemsTxtVersion, nClassId, nLevel), 0);
    const int nGained = nLevel - nOldLevel; const int& nNewLevel = nLevel;
    if (nGained <= 0)
        return;

    D2UnitStrc* pLast = pUnit;
    for (D2ClientStrc* pClient = UNITS_GetClient(pUnit); pClient; pClient = pClient->pListNext)
    {
        D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient);
        if (pPlayer)
            pLast = pPlayer;
    }
    if (pLast == pUnit)
        rGame->nPlayerLevel = (unsigned char)STATLIST_GetUnitBaseStat(pUnit, 12, 0);

    D2CharStatsTxt* pCharStatsTxt = DATATBLS_GetCharStatsTxtRecord(rGame->nItemsTxtVersion, nClassId);
    if (!pCharStatsTxt)
        return;

    STATLIST_SetUnitStat(pUnit, 7, STATLIST_GetUnitBaseStat(pUnit, 7, 0) + ((pCharStatsTxt->nLifePerLevel * nGained) << 6), 0);
    const int nMaxLife = STATLIST_UnitGetStatValue(pUnit, 7, 0);
    if (STATLIST_UnitGetStatValue(pUnit, 6, 0) > 0)
        STATLIST_SetUnitStat(pUnit, 6, nMaxLife, 0);
    STATLIST_SetUnitStat(pUnit, 9, STATLIST_GetUnitBaseStat(pUnit, 9, 0) + ((pCharStatsTxt->nManaPerLevel * nGained) << 6), 0);
    
    STATLIST_SetUnitStat(pUnit, 8, STATLIST_UnitGetStatValue(pUnit, 9, 0), 0);
    STATLIST_SetUnitStat(pUnit, 11, STATLIST_GetUnitBaseStat(pUnit, 11, 0) + ((pCharStatsTxt->nStaminaPerLevel * nGained) << 6), 0);
    STATLIST_SetUnitStat(pUnit, 10, STATLIST_UnitGetStatValue(pUnit, 11, 0), 0);
    PLAYERSTATS_AddStat(pUnit, 4, pCharStatsTxt->nStatPerLevel * nGained);
    PLAYERSTATS_AddStat(pUnit, 5, pCharStatsTxt->nSkillsPerLevel * nGained);
    SUNIT_AttachSound(pUnit, 2, pUnit);
    sub_000000014032D800(rGame, sub_000000014035FD50, pUnit);
    sub_00000001402D4290(rGame, pUnit);
    ITEMMODE_RecalcEquippedItemStates(rGame, pUnit, 0);
    UNITS_RefreshInventory(pUnit, 1);
    rGame->pInformation->UpdatePlayer(rGame->nServerToken, sub_000000014023AB20(pUnit), (unsigned short)nClassId, (unsigned short)nLevel);
}
