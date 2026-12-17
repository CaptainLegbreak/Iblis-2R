// 0x00000001405A3450  Source/D2Game/Quests/a2q2.cpp
// Adapted from Iblis-Codex's ACT2Q2_Callback04_ItemPickedUp (1.14d, Source/D2Game/Quests/a2q2.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2ItemsTxt
{
    char _unk0x00[0x80];
    unsigned int dwCode;                             // +0x80
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned int nDataFlag, int nItemId);   // 0x0000000140314110
// iblis: differs an unsigned int data set reproduces the caller's r8 for the game pointer it zero-extends from
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);
int ACT2Q2_ShouldUpdateQuestStatus(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405A1640
void QUESTS_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char nQuestId);   // 0x0000000140517940

static __forceinline void ACT2Q2_CycleStatusIfDone(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    if (ACT2Q2_ShouldUpdateQuestStatus(pGame, pPlayer))
    {
        QUESTS_StatusCyclerEx(pGame, pPlayer, 9);
    }
}

// 0x00000001405A3450
void ACT2Q2_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
#line 515 "D2Game\\src\\Quests\\a2q2.cpp"
    const int nItemId = UNITS_GetUnitClassId(pQuestArg->pTarget, __FILE__, __LINE__);
    const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pQuestData->pGame->nDataSet, nItemId);
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    const int bLeftTown = QUESTRECORD_GetQuestState(pQuestFlags, 10, 3);

    pQuestData->nStatusFlags = 0;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pPlayer);
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (pQuestData->nActNo == DRLG_GetActNoFromLevelId(pQuestArg->pGame->nDataSet, nLevelId))
    {
        ACT2Q2_ShouldUpdateQuestStatus(pQuestArg->pGame, pQuestArg->pPlayer);
    }

    if (pItemsTxtRecord->dwCode == ' 1rt' && !bLeftTown)
    {
        pQuestData->fLastState = 1;
        ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        return;
    }

    if (pItemsTxtRecord->dwCode == ' piv')
    {
        if (bLeftTown)
        {
            pQuestData->fLastState = 2;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
        else
        {
            pQuestData->fLastState = 6;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
        return;
    }

    if (pItemsTxtRecord->dwCode == ' xob')
    {
        if (!bLeftTown)
        {
            pQuestData->fLastState = 6;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
        else
        {
            pQuestData->fLastState = 2;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
        return;
    }

    if (pItemsTxtRecord->dwCode == ' fsm')
    {
        if (!bLeftTown)
        {
            pQuestData->fLastState = 6;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
        else
        {
            pQuestData->fLastState = 2;
            ACT2Q2_CycleStatusIfDone(pQuestData->pGame, pQuestArg->pPlayer);
        }
    }
}
