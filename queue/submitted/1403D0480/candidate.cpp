// Opens the portal in town that Cain came through: the object that marks the place is remembered and Cain set beside it, then
// the portal is made where Cain stands.
#include "D2Assert.h"

// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2QuestControlStrc;
struct D2GameStrc
{
    char _unk0x00[0x21D8];
    D2QuestControlStrc* pQuestControl;  // 0x21D8
    char _unk0x21E0[0x50];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

// Its body is here because the original knew which registers it leaves alone.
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

struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nPosX;                   // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    int dwAnimMode;                         // 0x0C
    char _unk0x10[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    int _pad04;
    D2GameStrc* pGame;                      // 0x08
    char _unk0x10[0x61];
    unsigned char bCainSpawned;             // 0x71
    unsigned char bSpawnPending;            // 0x72
    char _unk0x73[0x19];
    unsigned int nCainId;                   // 0x8C
    unsigned int nObjectId;                 // 0x90
    unsigned char bObjectKnown;             // 0x94
    char _unk0x95[0x17];
    int nObjectX;                           // 0xAC
    int nObjectY;                           // 0xB0
    char _unk0xB4[5];
    unsigned char bPortalAsked;             // 0xB9
    char _unk0xBA[4];
    unsigned char bPortalSpawned;           // 0xBE
    char _unk0xBF[13];
    unsigned int nCC;                       // 0xCC, the portal
    char _unk0xD0[0x240];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;            // 0x00
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void ACT1Q4_SpawnCainInTown(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403CC540
// iblis: differs the second argument is the room here
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
void* sub_000000014032B170(int nUnitType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nFlags, int nMode, int nUnitId, void* pContext);   // 0x000000014032B170

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pFirst; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuestId)
            return pQuest;
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppHead = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppHead)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppHead; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            D2_ASSERT(pUnit->pDynamicPath);
            return pUnit->pDynamicPath->nPosX;
        }
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            D2_ASSERT(pUnit->pDynamicPath);
            return pUnit->pDynamicPath->nPosY;
        }
        return 0;
    }
}

__forceinline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tGameCoords;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->nPosX;
            pCoord->nY = pUnit->pDynamicPath->nPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

// Keeps the object that marks where Cain appears, and brings Cain when that was waiting for it.
inline void ACT1Q4_InitCainObject(D2GameStrc* pGame, D2UnitStrc* pObject, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 4);
    if (!pQuest)
        return;
    pQuest->nObjectId = pObject ? pObject->dwUnitId : -1;
    pQuest->bObjectKnown = 1;
    pQuest->nObjectX = nX;
    pQuest->nObjectY = nY;
    if (pQuest->bSpawnPending == 1 && !pQuest->bCainSpawned)
        ACT1Q4_SpawnCainInTown(pGame, pRoom, nX, nY);
}

// 0x00000001403D0480
void sub_00000001403D0480(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 4);
    if (!pQuest)
        return;
    pQuest->bPortalAsked = 1;
    pQuest->bSpawnPending = 1;
    if (pQuest->bObjectKnown != 1)
        return;
    D2UnitStrc* pObject = SUNIT_GetServerUnit(pGame, 2, pQuest->nObjectId);
    if (!pObject)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pObject);
    const int nObjectX = UNITS_GetX(pObject);
    const int nObjectY = UNITS_GetY(pObject);
    ACT1Q4_InitCainObject(pGame, pObject, pRoom, nObjectX, nObjectY);
    if (pQuest->bCainSpawned != 1)
        return;
    D2UnitStrc* pCain = SUNIT_GetServerUnit(pGame, 1, pQuest->nCainId);
    if (!pCain)
        return;
    D2CoordStrc tCoord;
    D2CoordStrc* pCoord = &tCoord;
    UNITS_GetCoords(pCain, pCoord);
    pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pCain), pCoord->nX, pCoord->nY);
    if (!pRoom)
        return;
    D2UnitStrc* pPortal = (D2UnitStrc*)sub_000000014032B170(2, 0xBD, pCoord->nX, pCoord->nY, pGame, pRoom, 1, 1, 0, nullptr);
    if (pPortal)
    {
        pQuest->bPortalSpawned = 1;
        pQuest->nCC = pPortal ? pPortal->dwUnitId : -1;
    }
}
