#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0xDD];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void sub_000000014035E2F0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x000000014035E2F0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
struct D2DataTablesStrc
{
    char p000[0x1500];
    int* pMaxLevels;                        // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
unsigned int sub_0000000140241190(unsigned char nVersion, int nClassId, int nLevel);   // 0x0000000140241190
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_00000001403ABA70(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403ABA70

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    // the second argument is never read and the link removed it, so its value here is not known
    sub_000000014035E2F0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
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
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    return sub_0000000140250EA0(pStats, (nStat << 16) + nLayer, pRecord);
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClassId)
{
    if (nClassId < 0 || nClassId >= 8)
        nClassId = 0;
    return GetTables(nVersion)->pMaxLevels[nClassId];
}

// ACT5Q5_RewardPlayer (1.14d, body from Iblis-Codex): gives a player the experience for the ancients, one level at most.
// 0x000000014038E0C0
void sub_000000014038E0C0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    QUESTS_UpdatePlayerFlags(pGame, pUnit);
    int nRewardExp = 1400000;
    switch (pGame->nDifficulty)
    {
    case 1:
        nRewardExp = 20000000;
        break;
    case 2:
        nRewardExp = 40000000;
        break;
    }
    const int nClassId = UNITS_GetClassId(pUnit);
    const int nMaxLevel = DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, nClassId);
    int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    if (nLevel >= nMaxLevel)
        return;
    const unsigned int nNextThreshold = sub_0000000140241190(pGame->nItemsTxtVersion, nClassId, nLevel + 1);
    const int nThreshold = nNextThreshold - sub_0000000140241190(pGame->nItemsTxtVersion, nClassId, nLevel);
    if (nRewardExp > nThreshold)
        nRewardExp = nThreshold;
    do
    {
        if (!nRewardExp)
            break;
        const int nNextExp = STATLIST_GetUnitBaseStat(pUnit, 30, 0);
        const unsigned int nDeltaExp = nNextExp - STATLIST_GetUnitBaseStat(pUnit, 13, 0);
        if (static_cast<unsigned int>(nRewardExp) >= nDeltaExp)
        {
            STATLIST_SetUnitStat(pUnit, 13, nNextExp, 0);
            STATLIST_SetUnitStat(pUnit, 29, nDeltaExp, 0);
            sub_00000001403ABA70(pGame, pUnit);
            nRewardExp -= nDeltaExp;
            nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
        }
        else
        {
            STATLIST_SetUnitStat(pUnit, 13, STATLIST_GetUnitBaseStat(pUnit, 13, 0) + nRewardExp, 0);
            nRewardExp = 0;
        }
    }
    while (nLevel < nMaxLevel);
}
