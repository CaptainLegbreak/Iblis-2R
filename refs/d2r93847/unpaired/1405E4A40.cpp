// 0x00000001405E4A40  D2Game\src\Quests\a4q2.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction52_DiabloSeal (1.14d 0x005B5630). D2R returns 0 unless the seal
// is neutral and 1 afterwards, keeps the quest's extra data inside the quest data, and asserts the seal's mode
// changed when it starts the Diablo timer.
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

struct D2Act4Quest2Strc
{
    unsigned char bTalkedToTyrael;                   // +0x00
    unsigned char bTimerCreated;                     // +0x01
    unsigned char bNeedToSpawnDiablo;                // +0x02
    unsigned char bEndGameTimerActive;               // +0x03
    char _unk0x04[0x8];
    unsigned char bSealActivated[5];                 // +0x0C
    char _unk0x11[0x7];
    unsigned long long dwTickCount;                  // +0x18
    char _unk0x20[0x38];
    int nBossesKilled;                               // +0x58
    char _unk0x5C[0x4];
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    union
    {
        D2Act4Quest2Strc tAct4Quest2;                // +0x20
    };
};

typedef int (*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_00000001405E5990(D2GameStrc* pGame, D2Act4Quest2Strc* pQuestDataEx);   // 0x00000001405E5990
int sub_00000001405E60F0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405E60F0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680

// 0x00000001405E4A40
int sub_00000001405E4A40(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt1 >> 7) + pOp->pGame->dwGameFrame, 0, 0, 0);

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 23);
    D2Act4Quest2Strc* pQuestDataEx = &pQuestData->tAct4Quest2;
#line 1100 "D2Game\\src\\Quests\\a4q2.cpp"
    const unsigned int nClassId = UNITS_GetUnitClassId(pOp->hObject, __FILE__, __LINE__);
    if (nClassId < 392 || nClassId > 396)
    {
        return 1;
    }

    const unsigned char* pEnd = pQuestDataEx->bSealActivated + 5;
    pQuestDataEx->bSealActivated[nClassId - 392] = 1;

    for (const unsigned char* pSeal = pQuestDataEx->bSealActivated; pSeal != pEnd; ++pSeal)
    {
        if (!*pSeal)
        {
            return 1;
        }
    }

    if (pQuestDataEx->nBossesKilled != 3)
    {
        return 1;
    }

    sub_00000001405E5990(pOp->pGame, pQuestDataEx);
    if (!pQuestDataEx->bTimerCreated)
    {
        pQuestDataEx->dwTickCount = 0;
        pQuestDataEx->bNeedToSpawnDiablo = 1;
        pQuestDataEx->bEndGameTimerActive = 0;
        pQuestDataEx->bTimerCreated = 1;
        QUESTS_CreateTimer(pQuestData, sub_00000001405E60F0, 1);
    }

#line 1118 "D2Game\\src\\Quests\\a4q2.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
