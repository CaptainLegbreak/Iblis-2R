#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Inventory;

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
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0xA8];
    D2GameStrc* pUnkD8;                     // 0x0D8
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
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
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x000000014032D450

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_000000014027D6D0(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuestId)
            return pQuest;
    }
    return nullptr;
}

struct D2Act2Quest2Strc
{
    char p000[0x18];
    int nBaseStaffs;                        // 0x018
    char p01C[0x4];
    int nHoradricCubes;                     // 0x020
    int nAmulets;                           // 0x024
    bool bHoradricScrollDropped;            // 0x028
    bool bCubeDropped;                      // 0x029
};

struct D2Act2Quest3Strc
{
    char p000[0x4];
    bool bTaintedSunAltarDestroyed;         // 0x004
};

inline bool ACT2Q3_IsAltarDestroyed(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 10);
    return pQuest && GetDataEx<D2Act2Quest3Strc>(pQuest)->bTaintedSunAltarDestroyed;
}

// ACT2Q2_StatusFilterCallback (1.14d, body from Iblis-Codex): the state the quest log shows for the Horadric staff.
// 0x000000014040AD90
bool ACT2Q2_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    if (!QUESTRECORD_GetQuestState(pFlags, 7, 0))
    {
        *pStatus = 0;
        return true;
    }

    if (QUESTRECORD_GetQuestState(pFlags, 10, 0) || QUESTRECORD_GetQuestState(pFlags, 10, 1))
    {
        if (!QUESTRECORD_GetQuestState(pFlags, 14, 0))
        {
            *pStatus = QUESTRECORD_GetQuestState(pFlags, 10, 10) ? 5 : 6;
            return true;
        }

        *pStatus = !QUESTRECORD_GetQuestState(pFlags, 10, 13) ? 11 : 13;
        return true;
    }

    *pStatus = 0;

    D2UnitStrc* pHoradricScroll = ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20317274);
    D2UnitStrc* pBaseStaff = ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x2066736D);
    D2UnitStrc* pBox = ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20786F62);
    D2UnitStrc* pAmulet = ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20706976);
    D2UnitStrc* pCubedStaff = ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20747368);
    const int bLeaveTown = QUESTRECORD_GetQuestState(pFlags, 10, 3);

    if (pBaseStaff && pBox && pAmulet)
    {
        if (QUESTRECORD_GetQuestState(pFlags, 10, 6))
            *pStatus = 3;
        else if (!bLeaveTown)
            *pStatus = 4;
        else
            *pStatus = 2;
        return true;
    }

    if (pCubedStaff)
    {
        *pStatus = QUESTRECORD_GetQuestState(pFlags, 10, 10) ? 5 : 6;
        return true;
    }

    if (pHoradricScroll && !QUESTRECORD_GetQuestState(pFlags, 10, 3))
    {
        *pStatus = 1;
        return true;
    }

    D2Act2Quest2Strc* pQuestDataEx = GetDataEx<D2Act2Quest2Strc>(pQuest);
    if (pQuestDataEx->bCubeDropped && !pQuestDataEx->nHoradricCubes
        || !pQuestDataEx->nAmulets && ACT2Q3_IsAltarDestroyed(pQuest->pGame)
        || pQuestDataEx->bHoradricScrollDropped && !pQuestDataEx->nBaseStaffs)
        *pStatus = 9;

    if (bLeaveTown)
    {
        *pStatus = 2;
        return true;
    }

    if (pAmulet || pBaseStaff || pBox)
        *pStatus = 4;

    return true;
}
