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
    char unk0x15[0x6A - 0x15];
    uint8_t b6A;                     // 0x6A
    char unk0x6B[0x2F0 - 0x6B];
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

inline int QUESTRECORD_GetQuestState2(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Marks the quest completed when the player's flags for it have its first or last state; otherwise sets its step
// from its own flags (state 3: 1/3, state 2: 1/2).
// 0x000000014038EDB0
void sub_000000014038EDB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2QuestDataStrc*& pQuest = pQuestData;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuest->nQuest;
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 3))
        {
            pQuest->nState = 1;
            pQuest->nInitNo = 3;
        }
        else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
        {
            pQuest->nState = 1;
            pQuest->nInitNo = 2;
        }
        return;
    }
    pQuest->b6A = 1;
}
