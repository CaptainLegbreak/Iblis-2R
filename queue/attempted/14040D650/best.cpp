// Quest record 12 (unless state 0 or 1 is set): copy quest 11's progress in as states 2, 3, 4 or 5.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x13 - 0x04];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x310 - 0x15];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct Game
{
    unsigned char reserved[0x21D8];
    QuestList* quests;                      // 0x21D8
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

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

inline D2QuestDataStrc* QUESTS_GetQuestData(Game* pGame, int nQuestId)
{
    if (pGame->quests)
    {
        for (D2QuestDataStrc* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuestId)
                return pQuest;
        }
    }
    return nullptr;
}

// 0x000000014040D650
int sub_000000014040D650(Game* game, D2UnitStrc* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        return 0;

    D2QuestDataStrc* quest = QUESTS_GetQuestData(game, 11);
    if (!quest)
        return 0;

    if (quest->nInitNo == 2)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 12, 2);
        return 0;
    }
    if (quest->nInitNo == 3)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 12, 3);
        return 0;
    }
    if (quest->nInitNo == 4)
    {
        if (quest->nState == 2 || quest->nState == 3)
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 4);
            return 0;
        }
        if (quest->nState == 4)
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 5);
    }
    return 0;
}
