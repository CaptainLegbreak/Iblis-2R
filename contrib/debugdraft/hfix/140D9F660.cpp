// A quest's data by its id, from the game's quest list.
#include "D2Assert.h"

struct D2QuestDataStrc
{
    int nId;                                 // +0x000
    char _unk0x004[0x30C];
    D2QuestDataStrc* pNext;                  // +0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirst;                 // +0x00
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestInfoStrc* pQuestInfo;             // +0x21D8
};

// 0x0000000140D9F660
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* ptGame, int nId)
{
    D2QuestInfoStrc* ptInfo = ptGame->pQuestInfo;
    if (nId < 0)
    {
#line 113 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
        D2_ASSERT(nId >= 0);
        return 0;
    }
    if (!ptInfo)
        return 0;
    D2QuestDataStrc* ptQuest = ptInfo->pFirst;
    while (ptQuest)
    {
        if (ptQuest->nId == nId)
            return ptQuest;
        ptQuest = ptQuest->pNext;
    }
    return 0;
}
