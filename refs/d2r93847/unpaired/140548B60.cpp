// 0x0000000140548B60  Source/D2Game/Quests/a5q1.cpp
// Based on Iblis-Codex ACT5Q1_SetRewardGranted (Source/D2Game/QUESTS/a5q1.cpp): marks Shenk's reward as granted in the
// player's quest record of the game's difficulty.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState);   // 0x0000000140325C00

// 0x0000000140548B60
void ACT5Q1_SetRewardGranted(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestInfo = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];

    QUESTRECORD_SetQuestState(pQuestInfo, 35, 0);
    QUESTRECORD_ClearQuestState(pQuestInfo, 35, 1);

    if (!QUESTRECORD_GetQuestState(pQuestInfo, 35, 15))
    {
#line 668 "D2Game\\src\\Quests\\a5q1.cpp"
        D2_ASSERT(QUESTS_GetQuestData(pGame, 31));
    }
}
