// 0x00000001405E3280  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex's ACT1Q4_UpdateObjects (1.14d, Source/D2Game/Quests/a1q4.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2QuestDataStrc;

typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef int(*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2Act1Quest4Strc
{
    char _unk0x00[0x30];
    int nInifussTreeGUID;                            // +0x30
    int nCainGibbetGUID;                             // +0x34
    char _unk0x38[0xE];
    unsigned char bTimerActive;                      // +0x46
    unsigned char bInifussTreeInitialized;           // +0x47
    unsigned char bCageModeChanged;                  // +0x48
    char _unk0x49[0x7];
    unsigned char bCompleted;                        // +0x50
    unsigned char bCainInTownSpawned;                // +0x51
    unsigned char bCainInTownSpawnPending;           // +0x52
    char _unk0x53[0x1];
    int nCainGibbetObjectMode;                       // +0x54
    char _unk0x58[0xA];
    unsigned char bCainRemovedFromTristram;          // +0x62
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
void SUNITINACTIVE_DeleteSingleListNode(D2GameStrc* pGame, short nUnitType, short nClassId, int nArg);   // 0x00000001405040D0
int ACT1Q4_Timer_RemoveCainFromTristram(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405DD430
int ACT1Q4_UnitIterate_RemoveCainFromTristram(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405DF8E0

// 0x00000001405E3280
void ACT1Q4_UpdateObjects(D2QuestDataStrc* pQuestData, bool bUseRemovalTimer, bool bMoveCainToTown)
{
    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->bCageModeChanged == 1)
    {
        D2UnitStrc* pCage = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nCainGibbetGUID);
#line 641 "D2Game\\src\\Quests\\a1q4.cpp"
        if (pCage && UNITS_GetUnitClassId(pCage, __FILE__, __LINE__) == 26)
        {
            if (UNITS_GetUnitMode(pCage) != 3)
            {
                UNITS_ChangeAnimMode(pCage, 3);
                pQuestDataEx->nCainGibbetObjectMode = 3;
            }
        }
        else
        {
            pQuestDataEx->nCainGibbetObjectMode = 3;
        }
    }
    else
    {
        pQuestDataEx->nCainGibbetObjectMode = 3;
    }

    if (pQuestDataEx->bInifussTreeInitialized == 1)
    {
        D2UnitStrc* pInifussTree = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nInifussTreeGUID);
        if (pInifussTree)
        {
            UNITS_ChangeAnimMode(pInifussTree, 1);
        }
    }

    if (bUseRemovalTimer)
    {
        if (!pQuestDataEx->bTimerActive)
        {
            pQuestDataEx->bTimerActive = 1;
            QUESTS_CreateTimer(pQuestData, ACT1Q4_Timer_RemoveCainFromTristram, 1);
        }
    }
    else if (bMoveCainToTown)
    {
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 1, nullptr, ACT1Q4_UnitIterate_RemoveCainFromTristram);
    }
    else
    {
        pQuestDataEx->bCompleted = 1;
        return;
    }

    if (!bMoveCainToTown)
    {
        pQuestDataEx->bCompleted = 1;
        return;
    }

    if (!pQuestDataEx->bCainRemovedFromTristram)
    {
        SUNITINACTIVE_DeleteSingleListNode(pQuestData->pGame, 1, 0x92, 0);
    }

    pQuestDataEx->bCompleted = 1;
    if (!pQuestDataEx->bCainInTownSpawned)
    {
        pQuestDataEx->bCainInTownSpawnPending = 1;
    }
}
