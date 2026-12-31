#include "D2Assert.h"

// After Iblis-Codex's D2GAME_DropItem (1.14d 0x00558AA0, Source/D2Game/ITEMS/Items.cpp), with D2R's additions
// (the update queue, the clients that see the room, the quest item difficulty check).

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2QuestDataStrc;
struct StatList;
struct StatRecord;
struct Target_140313930;

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    D2CoordStrc tCoords;                    // 0x08
    D2CoordStrc tGameCoords;                // 0x10
    char _unk0x18[0x20 - 0x18];
    unsigned char nUnitSize;                // 0x20
};

struct D2ItemDataStrc
{
    char _unk0x00[0x30];
    int nExpireFrame;                      // 0x30
    char _unk0x34[0x55 - 0x34];
    unsigned char nInvPage;                 // 0x55
};

struct D2QuestChainStrc
{
    D2QuestDataStrc* pQuestData;            // 0x00
    D2QuestChainStrc* pNext;                // 0x08
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x38 - 0x18];
    D2StaticPathStrc* pStaticPath;          // 0x38
    char _unk0x40[0x88 - 0x40];
    StatList* stats;                        // 0x88
    char _unk0x90[0xC0 - 0x90];
    D2QuestChainStrc* pQuestEvents;         // 0xC0
    char _unk0xC8[0x124 - 0xC8];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    struct D2ClientStrc* pClient;           // 0xF0
};

struct D2RoomListStrc_1402E7500
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char _unk0x08[0x40 - 0x08];
    unsigned int nRooms;                    // 0x40
};

struct D2GameStrc;

struct D2ClientStrc
{
    char _unk0x00[0x26C];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char _unk0x274[0x278 - 0x274];
    D2UnitStrc* pPlayer;                    // 0x278
    char _unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char _unk0x2B8[0x2C0 - 0x2B8];
    D2RoomListStrc_1402E7500* pRoom;       // 0x2C0
    char _unk0x2C8[0x4E0 - 0x2C8];
    unsigned int dwFlags;                   // 0x4E0
    char _unk0x4E4[0x628 - 0x4E4];
    D2ClientStrc* pListNext;                // 0x628
};

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nSlot;              // 0x104
    char _unk0x105[0x106 - 0x105];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x138 - 0x107];
    D2ClientStrc* pClientList;              // 0x138
};

struct Record_140214DE0
{
    char _unk0x00[0x13A];
    bool nFlag13A;                          // 0x13A
    unsigned char nFlag13B;                 // 0x13B
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    int nEventType;                         // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    unsigned int unk0x20;                   // 0x20
    int nMessage;                           // 0x28
    int nOption;                            // 0x30
    int n38;                                // 0x38
    void* p40;                              // 0x40
};

typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

struct D2QuestDataStrc
{
    char _unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    char _unk0x13[0x270 - 0x13];
    QuestCallback apfCallbacks[15];         // 0x270
};

void sub_0000000140237B70(D2UnitStrc* unit, D2ActiveRoomStrc* room, int x, int y);   // 0x0000000140237B70
void UNITROOM_AddUnitToRoom(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140262350
// iblis: differs the types this unit names for the same objects
void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* unit);   // 0x0000000140262880
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the types this unit names for the same objects
int ITEMS_GetGroundRemovalTime(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E7340
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
void sub_0000000140311DD0(Target_140313930* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag);   // 0x0000000140311DD0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline void DUNGEON_GameSubtileToClientCoords(int* pX, int* pY)
{
    int nX = *pX;
    int nY = *pY;
    *pX = 16 * (nX - nY);
    *pY = 8 * (nX + nY);
}

inline void UNITS_InitializeStaticPath(D2UnitStrc* ptUnit, D2ActiveRoomStrc* pRoom, D2CoordStrc tCoord)
{
    D2_ASSERT(ptUnit);
    D2StaticPathStrc* pPath = ptUnit->pStaticPath;
    pPath->nUnitSize = 0;
    pPath->tGameCoords.nX = tCoord.nX;
    pPath->tGameCoords.nY = tCoord.nY;
    pPath->pRoom = pRoom;
    int nConvX = tCoord.nX;
    int nConvY = tCoord.nY;
    DUNGEON_GameSubtileToClientCoords(&nConvX, &nConvY);
    pPath->tCoords.nX = nConvX;
    pPath->tCoords.nY = nConvY;
}

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        pItem->pItemData->nInvPage = nPage;
    }
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
    {
        return pClient->pPlayer;
    }
    if (!pClient->pPlayer)
    {
        return nullptr;
    }
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
    {
        pClient->pPlayer = nullptr;
    }
    return pPlayer;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }
    return ((D2PlayerDataStrc*)pPlayer->pItemData)->pClient;
}

inline void D2GAME_UpdateClientsInRoomWithItem(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    D2ClientStrc* pClient = pGame->pClientList;
    D2ClientStrc* pNext = pClient ? pClient->pListNext : nullptr;
    while (pClient)
    {
        D2ActiveRoomStrc** ppRooms = nullptr;
        unsigned int nRooms = 0;
        if (pClient->pRoom)
        {
            nRooms = pClient->pRoom->nRooms;
            ppRooms = pClient->pRoom->ppRooms;
        }

        for (D2ActiveRoomStrc** ppRoom = ppRooms; ppRoom != ppRooms + nRooms; ++ppRoom)
        {
            D2ActiveRoomStrc* pClientRoom = *ppRoom;
            if (pClientRoom == UNITS_GetRoom(pItem))
            {
                D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient);
                D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0 && ((D2PlayerDataStrc*)pPlayer->pItemData)->pClient == pClient);
                sub_0000000140311DD0((Target_140313930*)pClient, pItem, 2, 0, 0);
                break;
            }
        }

        pClient = pNext;
        pNext = pClient ? pClient->pListNext : nullptr;
    }
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId)
{
    if (!pUnit)
    {
        return 0;
    }

    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, nStatId << 16, pRecord);
}

inline bool QUESTS_CheckItemDifficulty(D2QuestArgStrc* pArgs)
{
    D2UnitStrc* pItem = pArgs->pTarget;
    if (pItem->dwUnitType == 4)
    {
        Record_140214DE0* pRecord = sub_0000000140214DE0(pArgs->pGame->nDataSet, pItem->dwClassId);
        if (pRecord->nFlag13A && pRecord->nFlag13B)
        {
            return STATLIST_UnitGetStatValue(pArgs->pTarget, 356) == pArgs->pGame->nSlot;
        }
    }
    return true;
}

inline void QUESTS_StatusCycler(D2QuestArgStrc* pArgs)
{
    if (!QUESTS_CheckItemDifficulty(pArgs))
    {
        return;
    }

    D2_ASSERT(pArgs->pTarget);
    for (D2QuestChainStrc* pChain = pArgs->pTarget->pQuestEvents; pChain; pChain = pChain->pNext)
    {
        D2QuestDataStrc* pQuest = pChain->pQuestData;
        if (pQuest->apfCallbacks[pArgs->nEventType] && pQuest->bActive == 1)
        {
            pQuest->apfCallbacks[pArgs->nEventType](pQuest, pArgs);
        }
    }
}

inline void QUESTS_ItemDropped(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    D2QuestArgStrc tArgs;
    tArgs.pGame = pGame;
    tArgs.nEventType = 5;
    tArgs.pTarget = pItem;
    tArgs.pPlayer = pPlayer;
    QUESTS_StatusCycler(&tArgs);
}

// 0x00000001402E7500
void D2GAME_DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    if (!pRoom)
    {
        return;
    }

    D2CoordStrc tCoord = { nX, nY };
    UNITS_InitializeStaticPath(pItem, pRoom, tCoord);
    sub_0000000140237B70(pItem, pRoom, nX, nY);
    UNITROOM_AddUnitToRoom(pItem, pRoom);
    UNITROOM_RemoveUnitFromUpdateQueue(pItem);
    pItem->dwFlags |= 2;
    UNITS_ChangeAnimMode(pItem, 3);
    ITEMS_SetInvPage(pItem, 0xFF);
    pItem->dwFlags |= 0x2000000;
    pItem->pItemData->nExpireFrame = ITEMS_GetGroundRemovalTime(pGame, pItem);

    pItem->dwFlags |= 0x1000;
    D2GAME_UpdateClientsInRoomWithItem(pGame, pItem);
    pItem->dwFlags &= ~0x3000;

    if (pUnit)
    {
        QUESTS_ItemDropped(pGame, pUnit, pItem);
    }
}
