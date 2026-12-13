// Quest record 27: while states 0 and 1 are clear, quest 24's nInitNo 2 sets state 5 when its byte at 0x3C is 1 (else state 2), and nInitNo 3 sets state 3.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x14 - 0x04];
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x3C - 0x15];
    unsigned char b3C;                      // 0x3C
    char unk0x3D[0x310 - 0x3D];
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

#define Get(s) QUESTRECORD_GetQuestState(pQuestFlags, 27, (s))

// 0x00000001404355E0
int sub_00000001404355E0(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (!Get(0) && !Get(1))
    {
        D2QuestDataStrc* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 24)
            quest = quest->next;
        if (quest)
        {
            if (quest->nInitNo == 2)
            {
                if (quest->b3C == 1)
                {
                    QUESTRECORD_SetQuestState(pQuestFlags, 27, 5);
                    return 0;
                }
                QUESTRECORD_SetQuestState(pQuestFlags, 27, 2);
            }
            else if (quest->nInitNo == 3)
                QUESTRECORD_SetQuestState(pQuestFlags, 27, 3);
        }
    }
    return 0;
}
