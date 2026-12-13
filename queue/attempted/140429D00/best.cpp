// Quest callback: unless this quest's record has state 0 or 15, derive its nState and nInitNo from record 5
// (states 4, 6, 5, 3, 2 in that order).
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char unk0x00[0x13];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nQuestRecordId;                     // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140429D00
void sub_0000000140429D00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer);
    int nQuest = pQuestData->nQuestRecordId;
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
