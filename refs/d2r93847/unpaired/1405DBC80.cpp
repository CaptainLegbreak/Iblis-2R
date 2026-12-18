// 0x00000001405DBC80  D2Game\src\Quests\a1q4.cpp
// Adapted from Iblis-Codex ACT1Q4_SpawnCainPortalInTown with OBJECTS_InitFunction54_CainStartPosition inlined
// (1.14d a1q4.cpp). D2R keeps the quest's extra data inline in the quest record and allocates the portal through
// the ten-argument SUNIT_AllocUnitData.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2QuestDataStrc
{
    char _unk0x00[0x71];
    unsigned char bCainInTownSpawned;                  // +0x71
    unsigned char bCainInTownSpawnPending;             // +0x72
    char _unk0x73[0x19];
    int nCainMonsterInTownGUID;                        // +0x8C
    int nCainObjectGUID;                               // +0x90
    unsigned char bCainObjectInitialized;              // +0x94
    char _unk0x95[0x17];
    int nTimerInvocations;                                  // +0xAC
    int nCainObjectY;                                  // +0xB0
    char _unk0xB4[0x5];
    unsigned char bChangePortalOutsideTownToSpecialMode; // +0xB9
    char _unk0xBA[0x4];
    unsigned char bCainPortalInTownSpawned;            // +0xBE
    char _unk0xBF[0xD];
    int nCainPortalInTownGUID;                         // +0xCC
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void ACT1Q4_SpawnCainInTown(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001405DCAA0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nAllocFlags, int nMode, int nOverrideUnitGUID, void* pArg);   // 0x0000000140490410
// iblis: differs this caller uses the result (the new unit) and passes the room it found as the sixth argument

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline void OBJECTS_InitFunction54_CainStartPosition(D2GameStrc* pGame, D2UnitStrc* pObject, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
    {
        return;
    }

#line 2103 "D2Game\\src\\Quests\\a1q4.cpp"
    pQuestData->nCainObjectGUID = UNITS_GetUnitId(pObject, __FILE__, __LINE__);
    pQuestData->bCainObjectInitialized = 1;
    pQuestData->nTimerInvocations = nX;
    pQuestData->nCainObjectY = nY;
    if (pQuestData->bCainInTownSpawnPending == 1 && !pQuestData->bCainInTownSpawned)
    {
        ACT1Q4_SpawnCainInTown(pGame, pRoom, nX, nY);
    }
}

// 0x00000001405DBC80
void ACT1Q4_SpawnCainPortalInTown(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
    {
        return;
    }

    pQuestData->bChangePortalOutsideTownToSpecialMode = 1;
    pQuestData->bCainInTownSpawnPending = 1;
    if (pQuestData->bCainObjectInitialized != 1)
    {
        return;
    }

    D2UnitStrc* pCainObject = SUNIT_GetServerUnit(pGame, 2, pQuestData->nCainObjectGUID);
    if (!pCainObject)
    {
        return;
    }

    D2ActiveRoomStrc* pObjectRoom = UNITS_GetRoom(pCainObject);
    const int nObjectX = UNITS_GetClientX(pCainObject);
    const int nObjectY = UNITS_GetClientY(pCainObject);
    OBJECTS_InitFunction54_CainStartPosition(pGame, pCainObject, pObjectRoom, nObjectX, nObjectY);

    if (pQuestData->bCainInTownSpawned != 1)
    {
        return;
    }

    D2UnitStrc* pCain = SUNIT_GetServerUnit(pGame, 1, pQuestData->nCainMonsterInTownGUID);
    if (!pCain)
    {
        return;
    }

    D2CoordStrc tCoord;
    UNITS_GetCoords(pCain, &tCoord);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pCain), tCoord.nX, tCoord.nY);
    if (!pRoom)
    {
        return;
    }

    D2UnitStrc* pPortal = sub_0000000140490410(2, 0xBD, tCoord.nX, tCoord.nY, pGame, pRoom, 1, 1, 0, nullptr);
    if (pPortal)
    {
        pQuestData->bCainPortalInTownSpawned = 1;
#line 2481 "D2Game\\src\\Quests\\a1q4.cpp"
        pQuestData->nCainPortalInTownGUID = UNITS_GetUnitId(pPortal, __FILE__, __LINE__);
    }
}
