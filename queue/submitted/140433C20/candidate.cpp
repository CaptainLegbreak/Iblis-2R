// Quest callback: outside item version 1, clears record 26 state 9 while record 28 state 0 is clear; then, unless
// this quest's record has state 0 or 15, derives nState/nInitNo from record 26 states 4, 3 and 2.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2QuestDataStrc
{
    char unk0x00[0x13];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nQuest;                             // 0x2F0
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

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~gnMasks[nBit & 7];
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// 0x0000000140433C20
void sub_0000000140433C20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer);

    if (pQuestArg->pGame->nItemsTxtVersion != 1)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 9) && !QUESTRECORD_GetQuestState(pQuestFlags, 28, 0))
            QUESTRECORD_ClearQuestState(pQuestFlags, 26, 9);
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 15))
        return;

    if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 4))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 3))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 2))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 2;
    }
}
