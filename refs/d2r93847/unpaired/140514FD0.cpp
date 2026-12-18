// 0x0000000140514FD0  Source/D2Game/Quests/Quests.cpp
// Based on Iblis-Codex QUESTS_GetGlobalState (Source/D2Game/QUESTS/QUESTS.CPP): the game's global quest record, once the quest set
// is picked.
#include "D2Assert.h"

struct D2BitBufferStrc;

struct D2QuestControlStrc
{
    char _unk0x00[0xC];
    int bPickedSet;                                  // +0x0C
    D2BitBufferStrc* pQuestFlags;                    // +0x10
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestControlStrc* pQuestControl;               // +0x21D8
};

int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x0000000140514FD0
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState)
{
    D2QuestControlStrc* pQuestControl = pGame->pQuestControl;
#line 2226 "D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(pQuestControl->bPickedSet);

    return QUESTRECORD_GetQuestState(pQuestControl->pQuestFlags, nQuestId, nState);
}
