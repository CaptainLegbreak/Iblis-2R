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
    unsigned char pad0000[0x13];
    unsigned char fLastState;
    unsigned char fState;
    unsigned char pad0015[0x6A - 0x15];
    unsigned char bQuestCompletedBefore;
    unsigned char pad006B[0x2F0 - 0x6B];
    int nQuestFilter;
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;
    unsigned char pad0008[0x10];
    D2UnitStrc* pPlayer;
};

enum
{
    QFLAG_REWARDGRANTED = 0,
    QFLAG_STARTED = 2,
    QFLAG_LEAVETOWN = 3,
    QFLAG_COMPLETEDBEFORE = 15
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* pFlags, int nFilter, int nState); // 0x0000000140325C50

// Adapted from the classic D2MOO version (MIT).
// 0x000000014054EF70
void ACT5Q5_Callback13_PlayerStartedGame(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, QFLAG_REWARDGRANTED) ||
        QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, QFLAG_COMPLETEDBEFORE))
        pQuestData->bQuestCompletedBefore = 1;
    else if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, QFLAG_LEAVETOWN) == 1)
    {
        pQuestData->fLastState = 1;
        pQuestData->fState = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, QFLAG_STARTED) == 1)
    {
        pQuestData->fLastState = 1;
        pQuestData->fState = 2;
    }
}
