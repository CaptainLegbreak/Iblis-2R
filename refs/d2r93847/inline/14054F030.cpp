struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x40];
    D2BitBufferStrc* pQuestData[3];
};

struct D2GameStrc
{
    unsigned char pad0000[0x104];
    unsigned char nDifficulty;
};

struct D2QuestDataStrc
{
    unsigned char pad0000[0x14];
    unsigned char fState;
};

enum
{
    QUEST_A5Q5_ANCIENTS = 0x23,
    QUESTSTATEFLAG_A5Q5 = 0x27,
    QFLAG_REWARDGRANTED = 0,
    QFLAG_STARTED = 2,
    QFLAG_LEAVETOWN = 3,
    STAT_LEVEL = 12
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* pFlags, int nFilter, int nState); // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* pFlags, int nFilter, int nState); // 0x0000000140325C00
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId); // 0x0000000140518220

// Adapted from the classic D2MOO version (MIT).
// 0x000000014054F030
int ACT5Q5_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, QUESTSTATEFLAG_A5Q5, QFLAG_REWARDGRANTED) == 1 ||
        STATLIST_GetUnitBaseStat(pUnit, STAT_LEVEL, 0) < 20 * (pGame->nDifficulty + 1))
        return 0;

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, QUEST_A5Q5_ANCIENTS);
    if (!pQuestData)
        return 0;

    if (pQuestData->fState == 2)
        QUESTRECORD_SetQuestState(pQuestFlags, QUESTSTATEFLAG_A5Q5, QFLAG_STARTED);
    else if (pQuestData->fState == 3)
        QUESTRECORD_SetQuestState(pQuestFlags, QUESTSTATEFLAG_A5Q5, QFLAG_LEAVETOWN);

    return 0;
}
