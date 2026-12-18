// 0x00000001405EF980  Source/D2Game/Quests/a3q4.cpp
// Adapted from Iblis-Codex's ACT3Q4_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a3q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2ItemDropStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);
typedef int(*QUESTUNITITERATE)(struct D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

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

struct D2Act3Quest4Strc
{
    char _unk0x00[0x1];
    unsigned char bWaitingForBoss;                   // +0x01
    unsigned char bBossAssigned;                     // +0x02
    char _unk0x03[0x9];
    unsigned char bJadeFigurineDropPending;          // +0x0C
    char _unk0x0D[0x3];
    int nGoldenBirdsInGame;                          // +0x10
    unsigned char bJadeFigurineDropped;              // +0x14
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
    char _unk0x15[0xB];
    D2Act3Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x38[0x238];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
};

void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* ptGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemType, int bIgnoreRarity);   // 0x000000014043FBF0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int ACT3Q4_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405F2000

// 0x00000001405EF980
void ACT3Q4_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    QUESTS_DebugOutput(pQuestData->pGame, "killed boss for quest", "D2Game\\src\\Quests\\a3q4.cpp", 814);

    D2Act3Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestData->bNotIntro || !pQuestDataEx->bBossAssigned || !pQuestDataEx->bJadeFigurineDropPending)
    {
        return;
    }

    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    if (pPlayer)
    {
        D2GameStrc* pGame = pQuestData->pGame;
        const int nQuestFilter = pQuestData->nQuestFilter;
        D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuestFilter, 0))
        {
            return;
        }
    }

    UNITS_SetDropItemCode(pQuestArg->pTarget, ' 43j');
    int nItemLevel;
    if (D2GAME_DropItemAtUnit(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0))
    {
        pQuestData->pfCallback[8] = nullptr;
        pQuestDataEx->bJadeFigurineDropPending = 0;
        ++pQuestDataEx->nGoldenBirdsInGame;
        pQuestDataEx->bJadeFigurineDropped = 1;
        if (pQuestData->fState < 1)
        {
            QUESTS_StateDebug(pQuestData, 1, "D2Game\\src\\Quests\\a3q4.cpp", 841);
        }

        if (!pQuestData->fLastState)
        {
            QUESTS_UnitIterate(pQuestData, 1, nullptr, ACT3Q4_UnitIterate_StatusCyclerEx, true);
            pQuestDataEx->bBossAssigned = 0;
            return;
        }
    }
    else
    {
        pQuestDataEx->bWaitingForBoss = 1;
    }
    pQuestDataEx->bBossAssigned = 0;
}
