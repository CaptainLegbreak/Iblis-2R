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

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same objects under the type names this unit uses
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x0000000140365F90

// 0x000000014165ABB0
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

extern const int gnAct4Q2NpcMessageIndices[];   // 0x000000014164E2F0

// ACT4Q2_Callback00_NpcActivate (1.14d, body from Iblis-Codex): picks what Tyrael and Cain say about Diablo.
// 0x0000000140432E80
void ACT4Q2_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0);
    const int bPrimaryGoalDone = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13);
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    const int bCustom3 = QUESTRECORD_GetQuestState(pQuestFlags, 26, 7);
    const int bCustom2 = QUESTRECORD_GetQuestState(pQuestFlags, 26, 6);
    const int bCustom5 = QUESTRECORD_GetQuestState(pQuestFlags, 26, 9);
    const int bCustom4 = QUESTRECORD_GetQuestState(pQuestFlags, 26, 8);

    if (pQuestData->pGame->nItemsTxtVersion == 1)
    {
        if (bCustom3 && nNpcId == 367)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 367, 2);
            return;
        }
        if (bCustom2 && nNpcId == 246)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 246, 2);
            return;
        }
        if (bCustom3)
        {
            if (nNpcId == 246)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 246, 3);
            return;
        }
        if (bCustom2)
        {
            if (nNpcId == 367)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 367, 3);
            return;
        }
    }

    if (bRewardGranted)
    {
        if (pQuestData->pGame->nItemsTxtVersion == 1)
            return;

        if (!bCustom5)
        {
            if (nNpcId == 367)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 367, 4);
            else if (nNpcId == 246)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 246, 5);
        }

        if (!bCustom4)
        {
            if (nNpcId == 246)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 246, 4);
            else if (nNpcId == 367)
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 367, 5);
        }
        return;
    }

    if ((pQuestData->fState < 4 || bPrimaryGoalDone) && pQuestData->bNotIntro && pQuestData->fState)
    {
        const int nIndex = gnAct4Q2NpcMessageIndices[pQuestData->fState];
        if (nIndex != -1 && static_cast<unsigned int>(nIndex) < 7)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
    }
}
