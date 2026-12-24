// While quest record 10 has neither state 0 nor state 3 set, count the player toward quest 9 (as 0x1403B1D50).
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x34 - 0x04];
    int nPlayerCount;                       // 0x34
    char unk0x38[0x310 - 0x38];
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

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x00000001403B1BE0
int sub_00000001403B1BE0(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)game, (Unit_1402C4E80*)player);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 10, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 10, 3))
    {
        D2QuestDataStrc* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 9)
            quest = quest->next;
        if (quest)
            ++quest->nPlayerCount;
    }
    return 0;
}
