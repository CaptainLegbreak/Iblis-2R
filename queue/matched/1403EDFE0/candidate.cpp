#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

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
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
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

// 0x0000000141578EC0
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

struct D2OptionalBoolStrc
{
    unsigned char nValue;                   // 0x00
    bool bHasValue;                         // 0x01

    D2OptionalBoolStrc(unsigned char n)
    {
        bHasValue = true;
        nValue = n;
    }
};

void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nCode, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same object under the type this unit uses

inline D2BitBufferStrc* UNITS_GetQuestFlags(D2UnitStrc* pPlayer, int nDifficulty)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    return pPlayer->pPlayerData->pQuestFlags[nDifficulty];
}

inline D2BitBufferStrc* UNITS_GetPlayerQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    return pPlayer->pPlayerData->pQuestFlags[pGame->nSlot];
}

struct D2Act3Quest2Strc
{
    char p000[0x10];
    int nEyesDropped;                       // 0x010
    int nBrainsDropped;                     // 0x014
    int nHeartsDropped;                     // 0x018
    int nFlailsDropped;                     // 0x01C
};

// Takes Khalim's relics from a player who has already finished the quest, on each difficulty.
inline void ACT3Q2_DeleteKhalimItems(D2QuestArgStrc* pQuestArg)
{
    for (int i = 0; i < 3; ++i)
    {
        if (QUESTRECORD_GetQuestState(UNITS_GetQuestFlags(pQuestArg->pPlayer, i), 18, 0))
        {
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20796571, i);
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20726871, i);
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20726271, i);
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20316671, i);
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20326671, i);
        }
    }
}

// ACT3Q2_Callback13_PlayerStartedGame (1.14d, body from Iblis-Codex): sets the quest's state from the player's record.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403EDFE0
void ACT3Q2_Callback13_PlayerStartedGame(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    ACT3Q2_DeleteKhalimItems(pQuestArg);

    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerQuestFlags(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
        return;

    if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 7))
    {
        pQuestData->fState = 2;
        pQuestData->nState = 7;
    }
    else
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 2))
        {
            pQuestData->fState = 2;
            pQuestData->nState = 7;
        }

        D2Act3Quest2Strc* pQuestDataEx = GetDataEx<D2Act3Quest2Strc>(pQuestData);
        if (pQuestDataEx->nEyesDropped + pQuestDataEx->nBrainsDropped + pQuestDataEx->nHeartsDropped + pQuestDataEx->nFlailsDropped)
        {
            pQuestData->fState = 2;
            pQuestData->nState = 7;
        }
    }
}
