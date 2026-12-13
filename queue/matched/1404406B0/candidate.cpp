#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2C - 0x15];
    int n2C;                                // 0x2C
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// QUESTS_SetGlobalState: sets a state in the game's shared quest record.
inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}

// Quest 22 status: if the player has quest 22's state 0 or 11 or quest 23's state 0, sets quest 22's state 13 in the
// game's record and marks the quest data's 0x2C field 2. Otherwise picks the quest's state and init step from the
// highest of quest 22's states 9 down to 2 that the player has.
// 0x00000001404406B0
void sub_00000001404406B0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 22, 11) || QUESTRECORD_GetQuestState(pQuestFlags, 23, 0))
    {
        QUESTS_SetGlobalState(pQuestData->pGame, 22, 13);
        pQuestData->n2C = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 9))
    {
        pQuestData->nState = 4;
        pQuestData->nInitNo = 5;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 8))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = 5;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 7))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 5;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 6))
    {
        pQuestData->nState = 4;
        pQuestData->nInitNo = 4;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 5))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = 4;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 4))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 4;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 3))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 2))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 3;
    }
}
