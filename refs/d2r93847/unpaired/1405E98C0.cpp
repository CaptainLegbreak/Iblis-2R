// 0x00000001405E98C0  Source/D2Game/Quests/a3q5.cpp
// Adapted from Iblis-Codex's ACT3Q5_SpawnCouncil (1.14d, Source/D2Game/Quests/a3q5.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

typedef int(*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2Act3Quest5Strc
{
    char _unk0x00[0x5];
    unsigned char bMonstersSpawned;                  // +0x05
    char _unk0x06[0xA];
    int nMonsterGUIDs[8];                            // +0x10
    int nSpawnCount;                                 // +0x30
    int nMonstersLeftToKill;                         // +0x34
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
    D2Act3Quest5Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT3Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405F20A0
int ACT3Q5_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405F0AA0

// 0x00000001405E98C0
void ACT3Q5_SpawnCouncil(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    if (!pQuestData || !pQuestData->bNotIntro)
    {
        return;
    }

    D2Act3Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bMonstersSpawned = 1;
    if (pQuestDataEx->nSpawnCount >= 6)
    {
        return;
    }

#line 553 "D2Game\\src\\Quests\\a3q5.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);

    for (int i = 0; i < pQuestDataEx->nSpawnCount; ++i)
    {
        if (pQuestDataEx->nMonsterGUIDs[i] == nUnitId)
        {
            return;
        }
    }

    pQuestDataEx->nMonsterGUIDs[pQuestDataEx->nSpawnCount] = nUnitId;
    ++pQuestDataEx->nSpawnCount;
    pQuestDataEx->nMonstersLeftToKill = pQuestDataEx->nSpawnCount;

    if (pQuestData->fState <= 1)
    {
        if (pQuestData->fLastState != 1)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 1, nullptr, ACT3Q5_UnitIterate_StatusCyclerEx, true);
        }
    }
    else
    {
        if (pQuestData->fLastState != 3)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 3, nullptr, ACT3Q5_UnitIterate_StatusCyclerEx, true);
        }
    }

    if (QUESTS_GetGlobalState(pQuestData->pGame, 17, 13) == 1)
    {
        QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a3q5.cpp", 583);
    }
    else
    {
        QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a3q5.cpp", 587);
    }

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT3Q5_UnitIterate_UpdateQuestStateFlags);
}
