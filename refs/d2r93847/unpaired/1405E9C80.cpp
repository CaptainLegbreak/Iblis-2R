// 0x00000001405E9C80  D2Game\src\Quests\a3q2.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction45_SewerLever (1.14d 0x005B8530, a3q2.cpp). D2R keeps the quest's
// extra data inside the quest data, returns 1 once the lever opened the stairs and asserts the lever's mode changed.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2Act3Quest2Strc
{
    unsigned char bSewerStairsInitialized;           // +0x00
    char _unk0x01[3];
    int nSewerStairsObjectGUID;                      // +0x04
    int nSewerStairsObjectMode;                      // +0x08
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    union
    {
        D2Act3Quest2Strc tAct3Quest2;                // +0x20
    };
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0

// 0x00000001405E9C80
int sub_00000001405E9C80(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 16);
    if (!pQuestData->tAct3Quest2.bSewerStairsInitialized)
    {
        return 0;
    }

    if (!SUNIT_GetServerUnit(pOp->pGame, 2, pQuestData->tAct3Quest2.nSewerStairsObjectGUID))
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt1 >> 8) + pOp->pGame->dwGameFrame, 0, 0, 0);
    pQuestData->tAct3Quest2.nSewerStairsObjectMode = 2;
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 7, pOp->pGame->dwGameFrame + 30, 0, 0, 0);
    QUESTS_TriggerFX(pOp->pGame, 9);
#line 957 "D2Game\\src\\Quests\\a3q2.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
