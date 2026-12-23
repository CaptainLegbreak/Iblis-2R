#include "D2Assert.h"

struct Unit;
struct Game;
struct Quest;
struct D2QuestTargetStrc;

struct D2UnitStrc
{
    char unk[0xC];
    unsigned int mode;
};
struct D2QuestDataStrc;
struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;
};
struct D2GameStrc
{
    char unk[0x21D8];
    D2QuestControlStrc* pQuestControl;
};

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
    int id;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char nState;                        // +0x13
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0xB];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char unk070[0x2A0];
    D2QuestDataStrc* next;
};

inline unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}
void UNITS_ChangeAnimMode(Unit* pUnit, int nMode);   // 0x000000014027F320
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId)
{
    if (pGame->pQuestControl)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pFirst; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nId)
            {
                return pQuest;
            }
        }
    }
    return nullptr;
}
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
void sub_000000014036B470(void* unused,Unit* player,Unit* unit,unsigned short message);   // 0x000000014036B470
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
int sub_000000014038F2E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014038F2E0
int sub_000000014038D2D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038D2D0

// 0x000000014038F3A0
int OBJECTS_OperateFunction65_AncientsAltar(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 35);
    if (!pQuestData->bNotIntro || pQuestData->nInitNo < 4)
    {
        if (pQuestData->tQuestDataEx.nActivePortalCount)
        {
            SUNIT_IterateUnitsOfType((D2GameStrc*)(reinterpret_cast<Game*>(pOp->pGame)), 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(reinterpret_cast<void (*)()>(sub_000000014038F2E0)));
        }

        sub_000000014036B470((void*)pOp->pGame, (Unit*)pOp->hPlayer, (Unit*)(reinterpret_cast<D2QuestTargetStrc*>(pOp->hObject)), 20002);
    }

    if (pQuestData->bNotIntro && pQuestData->nInitNo < 4)
    {
        if (pQuestData->nInitNo < 2)
        {
            QUESTS_StateDebug((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
        }

        if (pQuestData->nState != 3)
        {
            pQuestData->nState = 3;
            SUNIT_IterateUnitsOfType((D2GameStrc*)(reinterpret_cast<Game*>(pQuestData->pGame)), 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(reinterpret_cast<void (*)()>(sub_000000014038D2D0)));
        }
    }

    UNITS_ChangeAnimMode(reinterpret_cast<Unit*>(pOp->hObject), 1);
    pQuestData->tQuestDataEx.nAltarObjectMode = 2;

    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject));
    return 1;
}
