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

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x000000014031AB20

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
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

int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_0000000140281330(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % nMax;
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
    }
    return 0;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

// ACT2Q7_Callback00_NpcActivate (1.14d, body from Iblis-Codex): what the guard at the gate of Lut Gholein says.
// 0x00000001403BA5D0
void ACT2Q7_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (nNpcId != 377)
        return;

    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 30, 0))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 9, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 9, 13)
            || QUESTRECORD_GetQuestState(pQuestFlags, 9, 1) || QUESTS_GetGlobalState(pQuestArg->pGame, 9, 13))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 377, ITEMS_RollRandomNumber(UNITS_GetSeed(pQuestArg->pPlayer)) % 3 + 2);
            return;
        }

        D2QuestDataStrc* pRadamentQuest = QUESTS_GetQuestData(pQuestData->pGame, 8);
        if (pRadamentQuest && !pRadamentQuest->bNotIntro)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 377, ITEMS_RollRandomNumber(UNITS_GetSeed(pQuestArg->pPlayer)) % 3 + 2);
            return;
        }

        if (!QUESTRECORD_GetQuestState(pQuestFlags, 30, 13))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 377, SEED_RollLimitedRandomNumber(UNITS_GetSeed(pQuestArg->pPlayer), 2));
            return;
        }
    }

    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 377, ITEMS_RollRandomNumber(UNITS_GetSeed(pQuestArg->pPlayer)) % 3 + 2);
}
