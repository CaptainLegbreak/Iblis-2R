#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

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
    char unk0x00[0x13];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
static const int gnQuestStateClearMasks[8] = { ~1, ~2, ~4, ~8, ~16, ~32, ~64, ~128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    uint8_t* pBuffer = pQuestFlags->pBuffer;
    const int nBit = nQuest * 16 + nState;
    pBuffer[nBit >> 3] &= gnQuestStateClearMasks[nBit & 7];
}

// Clears the quest's state 4, then, unless the quest's state 0, 15 or 1 is set, moves the quest to state 1 at init
// step 3 when its state 3 is set, or at init step 2 when its state 2 is set.
// 0x0000000140388400
void sub_0000000140388400(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuestId = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_ClearQuestState(pQuestFlags, nQuestId, 4);
    const int nQuest = pQuestData->nQuest;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15)
        || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 3))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 2;
    }
}
