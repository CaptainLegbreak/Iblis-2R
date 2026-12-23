#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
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
struct D2Act1Quest3Strc
{
    char p000[0xA0];
    bool bPartyHasMalus;                    // 0x0A0
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char fLastState;               // 0x013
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
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

void sub_000000014037E200(D2GameStrc* pGame, unsigned short nPartyId, UnitCallback pfnCallback, void* pArg);   // 0x000000014037E200
unsigned short sub_000000014037E960(void* pParty, D2UnitStrc* pPlayer);   // 0x000000014037E960
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x000000014032D450
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820
int sub_0000000140423430(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140423430


// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act1Quest3Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest3Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nDifficulty;
    Inventory* pInventory = sub_000000014027D6D0(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
        return sub_000000014037E960(pPlayer->pUnkD8, pPlayer);
    return 0xFFFF;
}

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_00000001402CA820(pGame->pQuestControl->pQuestFlags, nQuest, nState);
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

inline bool HasHoradricMalus(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer)
{
    D2Act1Quest3Strc* pQuestDataEx = GetDataEx(pQuest);
    D2_ASSERT(pPlayer);
    if (ITEMS_FindQuestItem(static_cast<D2GameStrc*>(pPlayer->pUnkD8), pPlayer, 0x206D6468))
        return true;
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
    {
        pQuestDataEx->bPartyHasMalus = false;
        sub_000000014037E200(pQuest->pGame, nPartyId, sub_0000000140423430, nullptr);
        if (pQuestDataEx->bPartyHasMalus)
            return true;
    }
    return false;
}

// ACT1Q3_StatusFilterCallback (1.14d, body from Iblis-Codex): the status that the quest log shows for the Horadric Malus.
// 0x00000001404234B0
bool sub_00000001404234B0(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    *pStatus = 0;
    if (QUESTRECORD_GetQuestState(pFlags, 3, 1))
    {
        *pStatus = 10;
        return true;
    }
    if (HasHoradricMalus(pQuest, pPlayer))
    {
        if (!QUESTRECORD_GetQuestState(pFlags, 3, 0))
            *pStatus = 2;
        return true;
    }
    if (!pQuest->bNotIntro)
        return true;
    if (QUESTRECORD_GetQuestState(pFlags, 3, 13))
    {
        *pStatus = !QUESTRECORD_GetQuestState(pFlags, 3, 1) ? 13 : 10;
        return true;
    }
    if (QUESTRECORD_GetQuestState(pFlags, 3, 14))
    {
        *pStatus = 12;
        return true;
    }
    if (pQuest->fState < 5)
    {
        *pStatus = pQuest->fLastState;
        return true;
    }
    if (QUESTS_GetGlobalState(pQuest->pGame, 3, 13))
    {
        if (STATLIST_GetUnitBaseStat(pPlayer, 12, 0) >= 8)
            *pStatus = 12;
        else
            *pStatus = 4;
    }
    return true;
}
