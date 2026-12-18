// 0x00000001405A5920  Source/D2Game/Quests/a2q5.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex's ACT2Q5_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a2q5.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestGUIDStrc;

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
    char _unk0x20[0x10];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0xC];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x1CB];
    char tPlayerGUIDs_1E8[1];                            // +0x1E8
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
void QUESTS_NPCActivateSpeeches(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
int ACT2Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405A7230

// 0x00000001405A5920
void ACT2Q5_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if ((unsigned short)(pQuestArg->nMessageIndex - 419) > 10)
    {
        return;
    }

    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 13, 1))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 13, 13))
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 13, nullptr, ACT2Q5_UnitIterate_StatusCyclerEx, true);
            QUESTS_SetGlobalState(pQuestData->pGame, 13, 13);
            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a2q5.cpp", 218);
        }

#line 220 "D2Game\\src\\Quests\\a2q5.cpp"
        QUESTS_AddPlayerGUID((D2QuestGUIDStrc*)pQuestData->tPlayerGUIDs_1E8, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
        QUESTRECORD_SetQuestState(pQuestFlags, 13, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, 13, 1);
    }

    QUESTS_NPCActivateSpeeches(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
}
