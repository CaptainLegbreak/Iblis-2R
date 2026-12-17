// 0x0000000140546E80  Source/D2Game/Quests/a5q5.cpp
// Adapted from Iblis-Codex's OBJECTS_OperateFunction65_AncientsAltar (1.14d, Source/D2Game/Quests/a5q5.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

typedef int(*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    char _unk0x18[0x8];
    int nObjectIdx;                                  // +0x20
};

struct D2Act5Quest5Strc
{
    char _unk0x00[0xC];
    int nActivePortalCount;                          // +0x0C
    char _unk0x10[0x3C];
    int nAltarObjectMode;                            // +0x4C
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
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
void sub_0000000140517E90(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pObject, int nMessage);   // 0x0000000140517E90
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int ACT5Q5_UnitIterate_ClosePortals(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014054E8D0
int ACT5Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140550920

// 0x0000000140546E80
int OBJECTS_OperateFunction65_AncientsAltar(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 35);
    if (!pQuestData->bNotIntro || pQuestData->fState < 4)
    {
        if (pQuestData->tQuestDataEx.nActivePortalCount)
        {
            SUNIT_IterateUnitsOfType(pOp->pGame, 0, nullptr, ACT5Q5_UnitIterate_ClosePortals);
        }

        sub_0000000140517E90(pOp->pGame, pOp->hPlayer, pOp->hObject, 20002);
    }

    if (pQuestData->bNotIntro && pQuestData->fState < 4)
    {
        if (pQuestData->fState < 2)
        {
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a5q5.cpp", 1243);
        }

        if (pQuestData->fLastState != 3)
        {
            QUESTS_UnitIterate(pQuestData, 3, nullptr, ACT5Q5_UnitIterate_StatusCyclerEx, true);
        }
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    pQuestData->tQuestDataEx.nAltarObjectMode = 2;

#line 1250 "D2Game\\src\\Quests\\a5q5.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject));
    return 1;
}
