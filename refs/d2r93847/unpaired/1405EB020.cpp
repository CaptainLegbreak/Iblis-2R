// 0x00000001405EB020  D2Game\src\Quests\a3q2.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction57_KhalimChest (1.14d 0x005B8860). D2R returns 0 unless the chest is
// neutral, asserts the selection change and the mode change, and keeps the quest's extra data inside the quest data.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2SeedStrc;
struct D2ItemDropStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

struct D2Act3Quest2Strc
{
    char _unk0x00[0xC];
    int nItemDropCount;                              // +0x0C
    int nEyesDropped;                                // +0x10
    int nBrainsDropped;                              // +0x14
    int nHeartsDropped;                              // +0x18
    char _unk0x1C[0x8];
    unsigned char bEyeDropped;                       // +0x24
    unsigned char bBrainDropped;                     // +0x25
    unsigned char bHeartDropped;                     // +0x26
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    union
    {
        D2Act3Quest2Strc tAct3Quest2;                // +0x20
    };
};

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_0000000140517DD0(D2ObjOperateFnStrc* pOp);   // 0x0000000140517DD0
D2SeedStrc* sub_0000000140518270(D2GameStrc* pGame);   // 0x0000000140518270
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void sub_0000000140436340(D2GameStrc* pGame, D2UnitStrc* pTarget, int nTreasure, int nArg);   // 0x0000000140436340
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001405EDC10(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405EDC10
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemType, int bIgnoreRarity);   // 0x000000014043FBF0
void sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0

// 0x00000001405EB020
int sub_00000001405EB020(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

#line 1143 "D2Game\\src\\Quests\\a3q2.cpp"
    D2_ASSERT(sub_0000000140517DD0(pOp));

    const int nCount = SEED_RollLimitedRandomNumber(sub_0000000140518270(pOp->pGame), 5) + 5;
    for (int i = 0; i < nCount; ++i)
    {
        sub_0000000140436340(pOp->pGame, pOp->hObject, ' dlg', 2);
    }

    UNITS_SetDropItemCode(pOp->hObject, ' rhq');

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 16);
    pQuestData->tAct3Quest2.nItemDropCount = 0;
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hPlayer, sub_00000001405EDC10);

    for (int i = 0; i < pQuestData->tAct3Quest2.nItemDropCount; ++i)
    {
        int nItemLevel;
        if (D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 1))
        {
            ++pQuestData->tAct3Quest2.nHeartsDropped;
            pQuestData->tAct3Quest2.bHeartDropped = 1;
        }
    }

    sub_00000001405930B0(pOp, 4);
#line 1161 "D2Game\\src\\Quests\\a3q2.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
