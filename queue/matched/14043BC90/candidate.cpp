#include "D2Assert.h"
struct D2GameStrc;
struct D2MonsterDataStrc { char unk0x00[0x1A]; unsigned char nTypeFlag; };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x118 - 0x18];
    int dwDropItemCode;                     // 0x118
    char unk0x11C[0x1BD - 0x11C];
    unsigned char tableIndex;              // 0x1BD
};
struct D2Act3Quest4Strc
{
    bool bDropped;                          // 0x00
    char unk0x01;                           // 0x01
    bool bDropPending;                      // 0x02
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    unsigned char bNotIntro;                // 0x11
    char unk0x12[0x20 - 0x12];
    D2Act3Quest4Strc tAct3Quest4;           // 0x20
    char unk0x23[0x2B0 - 0x23];
    void* p2B0;                             // 0x2B0
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
};
struct Record_14006CAE0 { char unk0x00[0x3C]; unsigned char nFlags; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char, int);   // 0x000000014006CAE0
D2UnitStrc* sub_000000014032CE10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pItemDrop, int nUnused, int nFlags);   // 0x000000014032CE10
// iblis: differs D2MOO's D2GAME_DropItemAtUnit: the third argument is the item quality and the dropped item is returned
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_000000014043A8B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014043A8B0
extern int questDebug;   // 0x0000000141D70684

inline bool IsSpecialMonster(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return false;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    if (!pData)
        return false;
    if (pData->nTypeFlag & 0xE)
        return true;
    return false;
}

inline int IsBossMonster(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags & 0x40;
}

// Quest event: once the quest is active, a killed boss (or unique/champion) drops item 'g33' at quality 2 and the
// players are notified; if nothing dropped the quest stops waiting for it.
// 0x000000014043BC90
void sub_000000014043BC90(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest4Strc* pQuestDataEx = &pQuestData->tAct3Quest4;

    if (questDebug)
        LogQuest(pQuestData->pGame, "killed boss for quest", 21, 4);
    if (!pQuestDataEx->bDropPending || !pQuestData->bNotIntro)
        return;
    if (!IsSpecialMonster(pQuestArg->pTarget) && !IsBossMonster(pQuestArg->pTarget))
        return;
    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropItemCode = 0x20333367;
    int nItemLevel;
    if (sub_000000014032CE10(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0))
    {
        pQuestDataEx->bDropped = 1;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043A8B0);
        pQuestData->p2B0 = nullptr;
    }
    else
    {
        pQuestDataEx->bDropPending = 0;
    }
}
