#include "D2Assert.h"

struct D2QuestDataStrc;
typedef void (*QuestCallback_1403B60E0)(D2QuestDataStrc* pQuest);

struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x308 - 0x04];
    QuestCallback_1403B60E0 pfnCallback;    // 0x308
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
struct Quest
{
    int id;                                 // 0x00
    Game* game;                             // 0x08
    unsigned char reserved;                 // 0x10
    unsigned char active;                   // 0x11
    unsigned char reserved2;                // 0x12
    unsigned char lastState;                // 0x13
    unsigned char state;                    // 0x14
    unsigned char reserved3[3];             // 0x15
    int nTargetQuest;                       // 0x18
};

void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x000000014031BB80

// Quest callback: when the quest is active and still at state 0, move it to state 1 and run the target quest's callback.
// 0x00000001403B60E0
bool sub_00000001403B60E0(Quest* pQuestData)
{
    if (!pQuestData->state && pQuestData->active == 1)
    {
        QUESTS_StateDebug((D2QuestDataStrc*)pQuestData, 1);
        int nTarget = pQuestData->nTargetQuest;
        QuestList* pList = pQuestData->game->quests;
        D2_ASSERT(nTarget >= 0);
        if (pList)
        {
            for (D2QuestDataStrc* pQuest = pList->first; pQuest; pQuest = pQuest->next)
            {
                if (pQuest->id == nTarget)
                {
                    pQuest->pfnCallback(pQuest);
                    break;
                }
            }
        }
    }
    return true;
}
