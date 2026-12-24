#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;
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
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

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

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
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

struct D2Act3Quest5Strc
{
    char p000[0xC];
    bool bOrbSmashed;                       // 0x00C
};

// ACT3Q2_StatusFilterCallback (1.14d, body from Iblis-Codex): the state the quest log shows for Khalim's relics.
// 0x00000001403ED630
bool ACT3Q2_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    *pStatus = 0;

    if (QUESTRECORD_GetQuestState(pFlags, 15, 0))
    {
        const int bStarted = QUESTRECORD_GetQuestState(pFlags, 18, 2);
        if (bStarted || pQuest->bNotIntro && pQuest->fState >= 2)
            *pStatus = 1;

        int nParts = 0;
        if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20326671))
        {
            D2QuestDataStrc* pOrbQuest = QUESTS_GetQuestData(pQuest->pGame, 19);
            const bool bNotSmashed = pOrbQuest ? !GetDataEx<D2Act3Quest5Strc>(pOrbQuest)->bOrbSmashed : true;
            if (bNotSmashed)
                *pStatus = 6;
            else
                *pStatus = 12;
            return true;
        }

        int bBaseFlail = 0;
        int bEye = 0;
        int bHeart = 0;
        int bBrain = 0;

        if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20316671))
        {
            ++nParts;
            bBaseFlail = 1;
        }
        if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20796571))
        {
            ++nParts;
            bEye = 1;
        }
        if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20726871))
        {
            ++nParts;
            bHeart = 1;
        }
        if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20726271))
        {
            ++nParts;
            bBrain = 1;
        }

        if (nParts == 4)
        {
            *pStatus = QUESTRECORD_GetQuestState(pFlags, 18, 5) ? 5 : 7;
            return true;
        }
        if (nParts)
        {
            if (!bEye)
                *pStatus = 1;
            else if (!bBrain)
                *pStatus = 2;
            else if (!bHeart)
                *pStatus = 4;
            else if (!bBaseFlail)
                *pStatus = 3;
            else
                *pStatus = 7;
            return true;
        }
        if (bStarted || pQuest->fState > 1)
            *pStatus = 1;
        else
            *pStatus = 0;
    }

    return true;
}
