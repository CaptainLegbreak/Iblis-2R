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

Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x0000000141578E10
const unsigned int g_dwInverseBitMasks[32] =
{
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFF7, 0xFFFFFFEF, 0xFFFFFFDF, 0xFFFFFFBF, 0xFFFFFF7F,
    0xFFFFFEFF, 0xFFFFFDFF, 0xFFFFFBFF, 0xFFFFF7FF, 0xFFFFEFFF, 0xFFFFDFFF, 0xFFFFBFFF, 0xFFFF7FFF,
    0xFFFEFFFF, 0xFFFDFFFF, 0xFFFBFFFF, 0xFFF7FFFF, 0xFFEFFFFF, 0xFFDFFFFF, 0xFFBFFFFF, 0xFF7FFFFF,
    0xFEFFFFFF, 0xFDFFFFFF, 0xFBFFFFFF, 0xF7FFFFFF, 0xEFFFFFFF, 0xDFFFFFFF, 0xBFFFFFFF, 0x7FFFFFFF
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

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] &= g_dwInverseBitMasks[nBit & 7];
}

inline D2UnitStrc* QUESTS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItem(pInventory, dwCode, nDifficulty);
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

struct D2OptionalByteStrc
{
    unsigned char nValue;                   // 0x00
    bool bHasValue;                         // 0x01

    D2OptionalByteStrc()
    {
        bHasValue = false;
    }

    D2OptionalByteStrc(unsigned char n)
    {
        bHasValue = true;
        nValue = n;
    }
};
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode, D2OptionalByteStrc* pDifficulty);   // 0x000000014031BC90

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode, unsigned char nDifficulty)
{
    D2OptionalByteStrc tDifficulty(nDifficulty);
    QUESTS_DeleteItemEx(pGame, pPlayer, dwCode, &tDifficulty);
}

inline void QUESTS_DeleteItemNow(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    D2OptionalByteStrc tDifficulty;
    QUESTS_DeleteItemEx(pGame, pPlayer, dwCode, &tDifficulty);
}

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2UnitStrc* pPlayer, int nDifficulty)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    return pPlayer->pPlayerData->pQuestFlags[nDifficulty];
}

// non-original: stands for an object with a destructor that the original had in scope; it only sets the order of the assert blocks.
struct ScopeObject { ~ScopeObject() {} };

inline D2BitBufferStrc* PLAYER_GetCurrentQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    return pPlayer->pPlayerData->pQuestFlags[pGame->nSlot];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}

struct D2Act3Quest3Strc
{
    char p000[0x1C];
    int nGidbinnsInGame;                    // 0x01C
    char p020[0xC];
    int nAltarObjectMode;                   // 0x02C
};

typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_00000001403EEE00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403EEE00

// ACT3Q3_Callback13_PlayerStartedGame (1.14d, body from Iblis-Codex); this build also takes the Gidbinn of the
// difficulties where it is no longer needed.
// 0x00000001403EFEF0
void ACT3Q3_Callback13_PlayerStartedGame(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;
    for (int i = 0; i < 3; ++i)
    {
        D2BitBufferStrc* pFlags = PLAYER_GetQuestFlags(pQuestArg->pPlayer, i);
        if (QUESTRECORD_GetQuestState(pFlags, 19, 0) || QUESTRECORD_GetQuestState(pFlags, 19, 7) || QUESTRECORD_GetQuestState(pFlags, 19, 8))
            QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367, i);
    }

    D2BitBufferStrc* pQuestFlags = PLAYER_GetCurrentQuestFlags(pQuestArg->pGame, pQuestArg->pPlayer);
    D2UnitStrc* pGidbinn = QUESTS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367);
    D2Act3Quest3Strc* pQuestDataEx = GetDataEx<D2Act3Quest3Strc>(pQuestData);
    if (pGidbinn)
        ++pQuestDataEx->nGidbinnsInGame;

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 0))
    {
        if (pGidbinn)
        {
            pQuestData->nState = 4;
            pQuestData->fState = 4;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403EEE00);
        }
        else if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 6))
        {
            pQuestDataEx->nAltarObjectMode = 2;
            pQuestData->fState = 5;
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 7))
            {
                pQuestData->nState = 5;
            }
            else if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
            {
                pQuestData->nState = 6;
            }
            else
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 19, 0);
                pQuestData->bNotIntro = false;
            }
        }
        else
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 5))
            {
                pQuestData->fState = 3;
                pQuestData->nState = 2;
            }

            if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 4) || QUESTRECORD_GetQuestState(pQuestFlags, 19, 3))
            {
                pQuestData->fState = 2;
                pQuestData->nState = 2;
            }
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 2))
            {
                pQuestData->fState = 3;
                pQuestData->nState = 1;
            }
        }
    }
    else
    {
        pQuestDataEx->nAltarObjectMode = 2;
    }
}
