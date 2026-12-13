// Marks quest record 35 done (sets state 0, clears state 1); unless state 15 is set, quest 31 must be loaded.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x14 - 0x04];
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x310 - 0x15];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct Game
{
    unsigned char reserved[260];
    unsigned char difficulty;               // 0x104
    unsigned char padding[8403];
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

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~gnMasks[nBit & 7];
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x0000000140387300
void sub_0000000140387300(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    QUESTRECORD_SetQuestState(pQuestFlags, 35, 0);
    QUESTRECORD_ClearQuestState(pQuestFlags, 35, 1);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 35, 15))
        return;

    D2QuestDataStrc* quest = game->quests ? game->quests->first : nullptr;
    while (quest && quest->id != 31)
        quest = quest->next;
    D2_ASSERT(quest);
}
