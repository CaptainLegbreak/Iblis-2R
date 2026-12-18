// 0x00000001405DD060  Source/D2Game/Quests/a1q3.cpp
// Based on Iblis-Codex ACT1Q3_UnitIterate_SetPrimaryGoalDone (Source/D2Game/QUESTS/a1q3.cpp): a player of level 8 or
// more who has neither the reward nor a pending one gets the quest's primary goal done and the reward pending.
struct D2UnitStrc;
struct D2BitBufferStrc;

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
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00

// 0x00000001405DD060
void ACT1Q3_UnitIterate_SetPrimaryGoalDone(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 3, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, 3, 1) == 1)
    {
        return;
    }

    if (STATLIST_GetUnitBaseStat(pUnit, 12, 0) < 8)
    {
        return;
    }

    QUESTRECORD_SetQuestState(pQuestFlags, 3, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 3, 1);
}
