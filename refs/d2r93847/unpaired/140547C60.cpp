// 0x0000000140547C60  ACT5Q4_SetRewardGranted (Iblis-Codex a5q4.cpp 0x0058BC00): marks Nihlathak's quest
// (quest flag 38) as done and its reward as taken.
// iblis: std:c++17

struct D2BitBufferStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x0000000140547C60
void ACT5Q4_SetRewardGranted(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];

    QUESTRECORD_SetQuestState(pQuestFlags, 0x26, 0);
    QUESTRECORD_ClearQuestState(pQuestFlags, 0x26, 1);

    QUESTRECORD_GetQuestState(pQuestFlags, 0x26, 0x0F);
}
