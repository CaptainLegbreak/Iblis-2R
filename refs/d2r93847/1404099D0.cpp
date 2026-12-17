// 0x00000001405A29C0  Source/D2Game/Quests/a2q1.cpp
// Adapted from Iblis-Codex's ACT2Q1_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a2q1.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ItemDropStrc;
struct D2ActiveRoomStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);
typedef int(*QUESTTIMER)(struct D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef int(*SUNITITERATE)(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2QuestArgStrc
{
    struct D2GameStrc* pGame;                        // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2Act2Quest1Strc
{
    unsigned char bRadamentKilled;                   // +0x00
    char _unk0x01[0x7];
    D2ActiveRoomStrc* pRoom;                         // +0x08
    char _unk0x10[0x2];
    unsigned char bStatusTimerStarted;               // +0x12
    char _unk0x13[0x1];
    int nSkillBookDropCount;                         // +0x14
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    struct D2GameStrc* pGame;                        // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act2Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x38[0x238];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
};

void QUESTS_DebugOutput(struct D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_SetGlobalState(struct D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* SUNIT_IterateUnitsOfType(struct D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(struct D2GameStrc* ptGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemType, int bIgnoreRarity);   // 0x000000014043FBF0
int ACT2Q1_UnitIterate_SetPrimaryGoalDoneForPartyMembers(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405A2F80
int ACT2Q1_UnitIterate_SetCompletionFlag(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405A2E40
int ACT2Q1_UnitIterate_DetermineSkillBookDropCount(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405A2EC0
int ACT2Q1_Timer_StatusCycler(struct D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405A1790

// 0x00000001405A29C0
void ACT2Q1_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    QUESTS_DebugOutput(pQuestData->pGame, "killed radament for quest", "D2Game\\src\\Quests\\a2q1.cpp", 460);
    QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a2q1.cpp", 461);
    QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuestFilter, 13);

    D2Act2Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bRadamentKilled = 1;
    pQuestData->pfCallback[2] = nullptr;
    pQuestDataEx->pRoom = UNITS_GetRoom(pQuestArg->pTarget);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT2Q1_UnitIterate_SetPrimaryGoalDoneForPartyMembers);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT2Q1_UnitIterate_SetCompletionFlag);
    pQuestDataEx->nSkillBookDropCount = 0;
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT2Q1_UnitIterate_DetermineSkillBookDropCount);

    if (!pQuestDataEx->bStatusTimerStarted)
    {
        pQuestDataEx->bStatusTimerStarted = 1;
        QUESTS_CreateTimer(pQuestData, ACT2Q1_Timer_StatusCycler, 12);
    }

    if (!pQuestDataEx->nSkillBookDropCount)
    {
        return;
    }

    UNITS_SetDropItemCode(pQuestArg->pTarget, ' ssa');
    for (int i = 0; i < pQuestDataEx->nSkillBookDropCount; ++i)
    {
        int nItemLevel;
        D2GAME_DropItemAtUnit(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0);
    }
}
