// 0x000000014059EEC0  Source/D2Game/Quests/a2q4.cpp
// Adapted from Iblis-Codex's OBJECTS_OperateFunction42_SanctuaryTome (1.14d, Source/D2Game/Quests/a2q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataFlag;                         // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    char _unk0x18[0x8];
    int nObjectIdx;                                  // +0x20
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];                               // +0x98
};

struct D2ActiveRoomStrc;

struct D2Act2Quest4Strc
{
    char _unk0x00[0x8];
    D2ActiveRoomStrc* pRoom;                         // +0x08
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
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pTarget, int nEvent, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720
void sub_0000000140517E90(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pObject, int nMessage);   // 0x0000000140517E90
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
typedef int(*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT2Q4_UnitIterate_SetPrimaryGoalDoneForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4F10
int ACT2Q4_UnitIterate_SetCompletionFlag(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4E70
int ACT2Q4_UnitIterate_UselessGoalCheck(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4ED0

// 0x000000014059EEC0
int OBJECTS_OperateFunction42_SanctuaryTome(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) > 2)
    {
        return 0;
    }

    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataFlag, pOp->nObjectIdx);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
    }

    sub_0000000140517E90(pOp->pGame, pOp->hPlayer, pOp->hObject, 396);

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 11);
    pQuestData->tQuestDataEx.pRoom = UNITS_GetRoom(pOp->hObject);
    if (pQuestData->bNotIntro && pQuestData->fState != 5)
    {
        QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a2q4.cpp", 1347);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT2Q4_UnitIterate_SetPrimaryGoalDoneForPartyMembers);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT2Q4_UnitIterate_SetCompletionFlag);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT2Q4_UnitIterate_UselessGoalCheck);
    }

    return 1;
}
