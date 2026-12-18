// 0x00000001405A1FD0  Source/D2Game/Quests/a2q6.cpp
// Adapted from Iblis-Codex ACT2Q6_Timer_UpdateObjects (1.14d, Source/D2Game/Quests/a2q6.cpp) and D2MOO (MIT): the
// quest timer that opens the tomb wall, turning the unused object and creating the portal to Duriel's lair beside
// the Horadric orifice.
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

struct D2Act2Quest6Strc
{
    char _unk0x00[0x3];
    unsigned char bTimerActive;                      // +0x03
    unsigned char bHoradricOrificeInitialized;       // +0x04
    char _unk0x05[0x1];
    unsigned char bUnusedObjectInitialized;          // +0x06
    char _unk0x07[0x4];
    unsigned char bDurielLairTombOpen;               // +0x0B
    unsigned char bDurielLairPortalNeedsToOpen;      // +0x0C
    unsigned char bObjectsNeedUpdate;                // +0x0D
    char _unk0x0E[0x12];
    int nHoradricOrificeGUID;                        // +0x20
    char _unk0x24[0x4];
    int nUnusedObjectGUID;                           // +0x28
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act2Quest6Strc tQuestDataEx;                   // +0x20
};

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs the created unit is returned and used here, and the sixth argument is the room it is created in
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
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

// 0x00000001405A1FD0
bool ACT2Q6_Timer_UpdateObjects(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    int nObjects = 0;
    if (pQuestData->tQuestDataEx.bObjectsNeedUpdate == 1)
    {
        if (pQuestData->tQuestDataEx.bUnusedObjectInitialized)
        {
            D2UnitStrc* pUnusedObject = SUNIT_GetServerUnit(pGame, 2, pQuestData->tQuestDataEx.nUnusedObjectGUID);
            if (pUnusedObject)
            {
                nObjects = 1;
                if (!UNITS_GetUnitMode(pUnusedObject))
                {
                    if (pQuestData->tQuestDataEx.bDurielLairPortalNeedsToOpen)
                    {
                        UNITS_ChangeAnimMode(pUnusedObject, 2);
                    }
                    else
                    {
                        UNITS_ChangeAnimMode(pUnusedObject, 1);
                        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnusedObject, "D2Game\\src\\Quests\\a2q6.cpp", 1206));
                        EVENT_SetEvent(pQuestData->pGame, pUnusedObject, 1, pQuestData->pGame->dwGameFrame + (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8), 0, 0, 0);
                    }
                }
            }
        }

        if (pQuestData->tQuestDataEx.bHoradricOrificeInitialized)
        {
            D2UnitStrc* pHoradricOrifice = SUNIT_GetServerUnit(pGame, 2, pQuestData->tQuestDataEx.nHoradricOrificeGUID);
            if (pHoradricOrifice)
            {
                const int nX = UNITS_GetClientX(pHoradricOrifice) - 13;
                const int nY = UNITS_GetClientY(pHoradricOrifice) + 3;
                D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pHoradricOrifice), nX, nY);
                if (pRoom)
                {
                    D2UnitStrc* pDurielLairPortal = sub_0000000140490410(2, 100, nX, nY, pGame, pRoom, 1, 1, 0, nullptr);
                    if (pDurielLairPortal)
                    {
                        ++nObjects;
                        if (pQuestData->tQuestDataEx.bDurielLairPortalNeedsToOpen)
                        {
                            UNITS_ChangeAnimMode(pDurielLairPortal, 2);
                        }
                        else
                        {
                            UNITS_ChangeAnimMode(pDurielLairPortal, 1);
                            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pDurielLairPortal, "D2Game\\src\\Quests\\a2q6.cpp", 1243));
                            EVENT_SetEvent(pQuestData->pGame, pDurielLairPortal, 1, pQuestData->pGame->dwGameFrame + (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8), 0, 0, 0);
                            DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pHoradricOrifice), 1);
                            DUNGEON_ToggleHasPortalFlag(pRoom, 1);
                        }
                    }
                }
            }
        }

        if (!nObjects)
        {
            return false;
        }

        pQuestData->tQuestDataEx.bDurielLairTombOpen = 1;
        pQuestData->tQuestDataEx.bObjectsNeedUpdate = 0;
    }

    pQuestData->tQuestDataEx.bTimerActive = 0;
    return true;
}
