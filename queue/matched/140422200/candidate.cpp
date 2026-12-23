#include "D2Assert.h"

struct D2QuestDataStrc;
typedef bool (*QuestCallback_140422200)(D2QuestDataStrc* pQuest);

struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x308 - 0x04];
    QuestCallback_140422200 pfnCallback;    // 0x308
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

void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

// QUESTS_GetQuestData, inlined across files by LTCG.
inline D2QuestDataStrc* QUESTS_GetQuestData(Game* pGame, int nQuest)
{
    QuestList* pList = pGame->quests;
    D2_ASSERT(nQuest >= 0);
    if (!pList)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pList->first; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuest)
            return pQuest;
    }
    return nullptr;
}

// Quest callback: an active quest at state 0 moves to state 1; a finished (state 5) or inactive one defers to the target quest's callback.
// 0x0000000140422200
bool sub_0000000140422200(Quest* pQuestData)
{
    if (!pQuestData->state && pQuestData->active == 1)
    {
        QUESTS_StateDebug((D2QuestDataStrc*)pQuestData, 1);
        return true;
    }
    if (pQuestData->state != 5 && pQuestData->active)
        return true;
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->game, pQuestData->nTargetQuest);
    if (!pQuest)
        return false;
    QuestCallback_140422200 pfnCallback = pQuest->pfnCallback;
    return pfnCallback(pQuest);
}
