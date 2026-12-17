#include "D2Assert.h"

struct D2QuestDataStrc
{
    int nQuestId;
    unsigned char pad[0x30c];
    D2QuestDataStrc* pNext;
};

struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;
};

struct D2GameStrc
{
    unsigned char pad[0x21d8];
    D2QuestControlStrc* pQuestControl;
};

// 0x0000000140518220
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestControlStrc* pControl = pGame->pQuestControl;
#line 113 "D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(nQuestId >= 0);
    if (nQuestId < 0 || !pControl)
        return nullptr;
    for (auto* pQuest = pControl->pFirst; pQuest; pQuest = pQuest->pNext)
    {
        if (pQuest->nQuestId == nQuestId)
            return pQuest;
    }
    return nullptr;
}
