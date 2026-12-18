// 0x00000001405DC670  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex's ACT1Q4_UpdateQuestStateOnActChange (1.14d, Source/D2Game/Quests/a1q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;

typedef int(*QUESTUNITITERATE)(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
typedef int(*SUNITITERATE)(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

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

struct D2Act1Quest4Strc
{
    char _unk0x00[0x50];
    unsigned char bCompleted;                        // +0x50
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x71[0x27F];
    int nQuestFilter;                                // +0x2F0
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void ACT1Q4_UpdateObjects(D2QuestDataStrc* pQuestData, bool bUseRemovalTimer, bool bMoveCainToTown);   // 0x00000001405E3280
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT1Q4_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E2D40
int ACT1Q4_UnitIterate_AddPlayerGUIDs(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E0780

// 0x00000001405DC670
void ACT1Q4_UpdateQuestStateOnActChange(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);

    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1 || pQuestData->tQuestDataEx.bCompleted)
    {
        return;
    }

    if (pQuestData->fState >= 6)
    {
        return;
    }

    QUESTS_DebugOutput(pQuestData->pGame, "Started quest", "D2Game\\src\\Quests\\a1q4.cpp", 491);
    ACT1Q4_UpdateObjects(pQuestData, false, true);
    QUESTS_StateDebug(pQuestData, 7, "D2Game\\src\\Quests\\a1q4.cpp", 2075);
    pQuestData->nStatusFlags = 0;
    QUESTS_UnitIterate(pQuestData, 5, pUnit, ACT1Q4_UnitIterate_StatusCyclerEx, true);
    QUESTS_SetGlobalState(pGame, 4, 13);
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, ACT1Q4_UnitIterate_AddPlayerGUIDs);
}
