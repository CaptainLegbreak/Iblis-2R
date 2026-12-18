// 0x00000001405E67C0  Source/D2Game/Quests/a4q1.cpp
// Adapted from Iblis-Codex's ACT4Q1_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a4q1.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);
typedef int(*QUESTTIMER)(struct D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef int(*SUNITITERATE)(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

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

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2Act4Quest1Strc
{
    char _unk0x00[0x4];
    D2CoordStrc pCoords;                             // +0x04
    char _unk0x0C[0x1];
    unsigned char bIzualGhostIsSpawning;             // +0x0D
    char _unk0x0E[0x2];
    unsigned char bNeedToSpawnIzualGhost;            // +0x10
    char _unk0x11[0x7];
    D2UnitStrc* pTargetUnit;                         // +0x18
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act4Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x40[0x230];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
};

void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014034A040
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
int ACT4Q1_UnitIterate_SetRewardPending(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E6C20
int ACT4Q1_UnitIterate_SetPrimaryGoalDoneForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E6B50
int ACT4Q1_UnitIterate_SetCompletionFlag(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E6AD0
int ACT4Q1_SpawnIzualGhost(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405E5D00

// 0x00000001405E67C0
void ACT4Q1_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    QUESTS_DebugOutput(pQuestData->pGame, "Finished quest", "D2Game\\src\\Quests\\a4q1.cpp", 468);

    pQuestData->pfCallback[2] = nullptr;
    QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a4q1.cpp", 470);
    pQuestData->pfCallback[8] = nullptr;

    pQuestDataEx->pTargetUnit = pQuestArg->pTarget;
    if (pQuestData->bNotIntro)
    {
        if (pQuestArg->pPlayer)
        {
            D2GameStrc* pGame = pQuestArg->pGame;
            D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 25, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 25, 1))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 25, 13);
                QUESTRECORD_SetQuestState(pQuestFlags, 25, 1);
                QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, pQuestData->nQuestFilter);
            }
        }

        pQuestDataEx->bNeedToSpawnIzualGhost = 1;
        UNITS_GetCoords(pQuestArg->pTarget, &pQuestDataEx->pCoords);

        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT4Q1_UnitIterate_SetRewardPending);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT4Q1_UnitIterate_SetPrimaryGoalDoneForPartyMembers);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT4Q1_UnitIterate_SetCompletionFlag);
    }

    if (!pQuestDataEx->bIzualGhostIsSpawning)
    {
        pQuestDataEx->bIzualGhostIsSpawning = 1;
        QUESTS_CreateTimer(pQuestData, ACT4Q1_SpawnIzualGhost, 3);
    }
}
