#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
};
struct D2ActiveRoomStrc;
struct D2Act1Quest4Strc
{
    char p000[0x9D];
    bool bCainPortalOutsideTownSpawned;     // 0x9D
    char p09E[0x2];
    unsigned int nCainPortalOutsideTownGUID; // 0xA0
    int nCainPortalOutsideTownX;            // 0xA4
    int nCainPortalOutsideTownY;            // 0xA8
};
struct D2QuestDataStrc
{
    int id;                           // 0x000
    char p004[0x1C];
    D2Act1Quest4Strc tState;                // 0x020
    char p0CC[0x244];
    D2QuestDataStrc* next;                 // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char p0000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY); // 0x0000000140255D60
void* AllocUnit(int nUnitType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short a7, int nMode, int a9, void* a10); // 0x000000014032B170

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuest)
            return pQuest;
    }
    return nullptr;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

// Cain's portal outside the town, opened beside the place the quest keeps for it.
// 0x00000001403D0290
int ACT1Q4_OpenCainPortalOutsideTown(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
        return 1;
    D2Act1Quest4Strc* pState = &pQuestData->tState;
    if (pState->bCainPortalOutsideTownSpawned)
        return 1;
    const int nX = pState->nCainPortalOutsideTownX + 1;
    const int nY = pState->nCainPortalOutsideTownY + 1;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom)
    {
        pState->nCainPortalOutsideTownX += 3;
        pState->nCainPortalOutsideTownY += 3;
        return 1;
    }
    D2UnitStrc* pPortal = static_cast<D2UnitStrc*>(AllocUnit(2, 189, nX, nY, pGame, pRoom, 1, 1, 0, nullptr));
    if (pPortal)
    {
        pState->bCainPortalOutsideTownSpawned = true;
        pState->nCainPortalOutsideTownGUID = UNITS_GetUnitId(pPortal);
        return 1;
    }
    return 1;
}
