#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x13 - 0x04];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x310 - 0x15];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc;
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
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

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

// Quest 12: unless its first or second state is set, copies the quest's progress into the player's flags: state 2 or 3 at
// step 2 or 3; at step 4, state 4 when its state is 2 or 3 and state 5 when it is 4.
// 0x000000014040D650
int sub_000000014040D650(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (!pQuestData)
        return 0;
    if (pQuestData->nInitNo == 2)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 12, 2);
        return 0;
    }
    if (pQuestData->nInitNo == 3)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 12, 3);
        return 0;
    }
    if (pQuestData->nInitNo == 4)
    {
        if (pQuestData->nState == 2 || pQuestData->nState == 3)
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 4);
        else if (pQuestData->nState == 4)
            {
            unsigned char* pByte = &pQuestFlags->pBuffer[24];
            *pByte |= 32;
        }
    }
    return 0;
}
