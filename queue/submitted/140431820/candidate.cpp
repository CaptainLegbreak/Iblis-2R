// Quest record 25: while state 0 is clear, set state 2 when quest 22's nInitNo is 2; when it is 3, set state 4 if its pending flag is set, else state 3.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x14 - 0x04];
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x2C - 0x15];
    unsigned char pending;                  // 0x2C
    char unk0x2D[0x310 - 0x2D];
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

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

#define Get(s) QUESTRECORD_GetQuestState(pQuestFlags, 25, (s))

// 0x0000000140431820
int sub_0000000140431820(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (!Get(0))
    {
        D2QuestDataStrc* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 22)
            quest = quest->next;
        if (quest)
        {
            if (quest->nInitNo == 2)
                QUESTRECORD_SetQuestState(pQuestFlags, 25, 2);
            else if (quest->nInitNo == 3)
            {
                if (quest->pending)
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 4);
                else
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 3);
            }
        }
    }
    return 0;
}
