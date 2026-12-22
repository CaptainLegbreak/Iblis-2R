// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x04[0x1C];
    bool bSewerStairsInitialized;           // 0x020
    char unk0x21[0x3];
    unsigned int nSewerStairsObjectGUID;    // 0x024
    int nSewerStairsObjectMode;             // 0x028
    char unk0x2C[0x2E4];
    D2QuestDataStrc* next;                 // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;           // 0x00
    char unk0x08[0x24];
    unsigned char n2C;                      // 0x2C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x148];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
    char unk0x174[0x2064];
    D2QuestInfoStrc* pQuestInfo;            // 0x21D8
    char unk0x21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
    D2UnitStrc* hPlayer;                    // 0x10
    void* pSeed;                            // 0x18
    int nObjectIdx;                         // 0x20
};

struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x98];
    int dwFrameCnt[8];                      // 0x98
};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void NotifyPlayer();   // 0x000000014036B560
// iblis: differs the same object under the type this unit uses
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, void (*pfCallback)());   // 0x0000000140378CE0
// iblis: differs the same object under the type this unit uses

// Defined here because the original keeps the id in r8d across the call: the link knew the callee leaves it alone.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline int UNITS_GetUnitMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (pGame->pQuestInfo)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestInfo->pLastQuest; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuest)
                return pQuest;
        }
    }
    return nullptr;
}

inline void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char n2C)
{
    pGame->pQuestInfo->n2C = n2C;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, NotifyPlayer);
}

// The lever in the sewers: once the stairs are there, it opens them.
// 0x0000000140439E80
int OBJECTS_OperateFunction45_SewerLever(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 16);
    if (!pQuestData->bSewerStairsInitialized)
        return 0;
    if (!SUNIT_GetServerUnit(pOp->pGame, 2, pQuestData->nSewerStairsObjectGUID))
        return 0;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const D2TxtRecord_000000014029C050* pObjectsTxtRecord = sub_000000014029C050(pOp->pGame->nItemsTxtVersion, pOp->nObjectIdx);
    Event(pOp->pGame, pOp->hObject, 1, (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8) + pOp->pGame->frame, nullptr, 0, 0, 0);
    pQuestData->nSewerStairsObjectMode = 2;
    Event(pOp->pGame, pOp->hObject, 7, pOp->pGame->frame + 30, nullptr, 0, 0, 0);
    QUESTS_TriggerFX(pOp->pGame, 9);
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
