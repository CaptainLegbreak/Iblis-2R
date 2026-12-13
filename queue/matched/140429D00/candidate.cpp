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

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Sets the quest's step from quest 5's flags (state 4: 1/3, state 6: 4/3, state 5: 3/2, state 3: 1/3,
// state 2: 1/2) unless the quest's first or last state flag is set.
// 0x0000000140429D00
void sub_0000000140429D00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15))
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 4))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 6))
    {
        pQuestData->nState = 4;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 5))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 3))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 2))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 2;
    }
}
