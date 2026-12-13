#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x1E8 - 0x10];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// QUESTS_FastRemovePlayerGUID: drops one id from the list by moving the last entry into its place.
inline void QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    const int nCount = pGUIDs->nGUIDCount;
    int* pGUID = pGUIDs->dwPlayerGUIDs;
    for (int i = 0; i < nCount; ++i, ++pGUID)
    {
        if (*pGUID == nGUID)
        {
            if (i != nCount - 1)
                *pGUID = pGUIDs->dwPlayerGUIDs[nCount - 1];
            --pGUIDs->nGUIDCount;
            return;
        }
    }
}

// When the player holds both of the quest's first two states, drops the player's unit id from the quest's player list.
// 0x000000014036B1F0
void sub_000000014036B1F0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1) && QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0)
        && pQuestData->tPlayerGUIDs.nGUIDCount > 0)
        QUESTS_FastRemovePlayerGUID(&pQuestData->tPlayerGUIDs, !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->dwUnitId);
}
