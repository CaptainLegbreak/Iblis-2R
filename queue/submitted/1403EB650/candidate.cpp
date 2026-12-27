#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2MapAIStrc
{
    int nPositions;                         // 0x00
    void* pPosition;                        // 0x08
};
struct D2BitBufferStrc;
struct D2RoomCoordListStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x1C];
    bool bHratliAlive;                      // 0x020
    bool b21;                    // 0x021
    bool bBossKilled;                   // 0x022
    bool timerStarted;                    // 0x023
    int nEndX;                              // 0x024
    int nEndY;                              // 0x028
    unsigned int dwHratliGUID;              // 0x02C
    bool bMapAIChanged;                     // 0x030
    char p031[0xF];
    D2MapAIStrc* pMapAI;                    // 0x040
    char p048[0x2C8];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    int bExecuting;                         // 0x08
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char p0000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2AiControlStrc
{
    char p00[0x78];
    D2MapAIStrc* pMapAI;                    // 0x78
};
struct D2MonsterDataStrc
{
    char p00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10C];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
};

int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState); // 0x0000000140281330

// The head of the list a unit is kept in. Defined here, not declared: the link knew which registers it leaves alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    D2RoomCoordListStrc* pRoomCoordList;                              // 0x10
    int nMonsterId;                                // 0x18
    int nAnimMode;                                // 0x1C
    int nUnitGUID;                          // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                                // 0x2C
    unsigned short nFlags;                     // 0x30
    void* p38;                              // 0x30
};
__declspec(noalias) D2UnitStrc* D2GAME_SpawnNormalMonster(D2UnkMonCreateStrc* pArgs);   // 0x00000001403E3D80
// Not in the original source: noalias stands for what the whole-program link knew, that the record it is given is neither kept nor returned.

// The helpers defined inline have no call here: the link inlined them.
inline D2UnitStrc* D2GAME_RestoreMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, unsigned int dwUnitGUID, int nMaxSearchRings, unsigned short nFlags)
{
    D2UnkMonCreateStrc t;
    t.p38 = nullptr;
    t.nUnitGUID = dwUnitGUID;
    t.nMonsterId = nClassId;
    t.nAnimMode = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.nMaxSearchRings = nMaxSearchRings;
    t.pRoomCoordList = nullptr;
    t.nFlags = nFlags;
    t.nX = nX;
    t.nY = nY;
    return D2GAME_SpawnNormalMonster(&t);
}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
        if (pQuest->id == nQuest)
            return pQuest;
    return nullptr;
}
inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_0000000140281330(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int dwUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnits = sub_000000014032BC10(nUnitType, pGame, dwUnitGUID);
    if (!ppUnits)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnits; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == dwUnitGUID)
            return pUnit;
    }
    return nullptr;
}

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};

// The place in the last town square where Hratli stands once the Compelling Orb is broken.
// 0x00000001403EB650
void OBJECTS_InitFunction50_HratliEnd(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pOp->pGame, 14);
    if (!pQuest)
        return;
    pQuest->bBossKilled = true;
    pQuest->nEndX = pOp->nX;
    pQuest->nEndY = pOp->nY;
    if (!QUESTS_GetGlobalState(pOp->pGame, 16, 13))
        return;
    if (pQuest->b21)
        return;
    D2UnitStrc* pHratli;
    if (pQuest->bHratliAlive)
    {
        if (SUNIT_GetServerUnit(pOp->pGame, 1, pQuest->dwHratliGUID))
        {
            pQuest->timerStarted = true;
            return;
        }
        pHratli = D2GAME_RestoreMonster(pOp->pGame, pOp->pRoom, pOp->nX, pOp->nY, 253, 1, pQuest->dwHratliGUID, -1, 0x20);
    }
    else
    {
        pHratli = D2GAME_RestoreMonster(pOp->pGame, pOp->pRoom, pOp->nX, pOp->nY, 253, 1, 0, -1, 0);
    }
    if (!pHratli)
        return;
    pQuest->dwHratliGUID = UNITS_GetUnitId(pHratli);
    pQuest->b21 = true;
    pHratli->dwFlagEx |= 0x3000000;
    if (pQuest->pMapAI && pQuest->pMapAI->pPosition && !pQuest->bMapAIChanged)
    {
        MONSTERS_GetAiControl(pHratli)->pMapAI = pQuest->pMapAI;
        pQuest->pMapAI = nullptr;
        pQuest->bMapAIChanged = true;
    }
}
