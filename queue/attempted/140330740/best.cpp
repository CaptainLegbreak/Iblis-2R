#include "D2Assert.h"

// After Iblis-Codex's D2GAME_DropItem (1.14d 0x00558AA0, Source/D2Game/ITEMS/Items.cpp), with D2R's additions
// (the update queue, the clients that see the room, the quest item difficulty check).

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2QuestDataStrc;
struct StatList;
struct StatRecord;
struct Target_14035EB80;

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
    int dwActionStamp;                      // 0x30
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

struct D2RoomListStrc_140330740
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char _unk0x08[0x40 - 0x08];
    unsigned int nRooms;                    // 0x40
};

struct D2GameStrc;

struct D2ClientStrc
{
    char _unk0x00[0x29C];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char _unk0x2A4[0x2A8 - 0x2A4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char _unk0x2B0[0x2E0 - 0x2B0];
    D2GameStrc* pGame;                      // 0x2E0
    char _unk0x2E8[0x2F0 - 0x2E8];
    D2RoomListStrc_140330740* pRooms;       // 0x2F0
    char _unk0x2F8[0x510 - 0x2F8];
    unsigned int dwFlags;                   // 0x510
    char _unk0x514[0x658 - 0x514];
    D2ClientStrc* pListNext;                // 0x658
};

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;              // 0x104
    char _unk0x105[0x106 - 0x105];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x138 - 0x107];
    D2ClientStrc* pClientList;              // 0x138
};

struct Record_14025BCE0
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

void sub_000000014027EAC0(D2UnitStrc* unit, D2ActiveRoomStrc* room, int x, int y);   // 0x000000014027EAC0
void sub_00000001402AA0C0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x00000001402AA0C0
void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* unit);   // 0x00000001402AA5F0
void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
int sub_00000001403305A0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001403305A0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
void sub_000000014035D020(Target_14035EB80* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag);   // 0x000000014035D020
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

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
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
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
        if (pClient->pRooms)
        {
            nRooms = pClient->pRooms->nRooms;
            ppRooms = pClient->pRooms->ppRooms;
        }

        for (D2ActiveRoomStrc** ppRoom = ppRooms; ppRoom != ppRooms + nRooms; ++ppRoom)
        {
            D2ActiveRoomStrc* pClientRoom = *ppRoom;
            if (pClientRoom == UNITS_GetRoom(pItem))
            {
                D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient);
                D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0 && ((D2PlayerDataStrc*)pPlayer->pItemData)->pClient == pClient);
                sub_000000014035D020((Target_14035EB80*)pClient, pItem, 2, 0, 0);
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

    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, nStatId << 16, pRecord);
}

inline bool QUESTS_CheckItemDifficulty(D2QuestArgStrc* pArgs)
{
    D2UnitStrc* pItem = pArgs->pTarget;
    if (pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pArgs->pGame->nDataSet, pItem->dwClassId);
        if (pRecord->nFlag13A && pRecord->nFlag13B)
        {
            return STATLIST_UnitGetStatValue(pArgs->pTarget, 356) == pArgs->pGame->nDifficulty;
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

// 0x0000000140330740
void D2GAME_DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    if (!pRoom)
    {
        return;
    }

    D2CoordStrc tCoord = { nX, nY };
    UNITS_InitializeStaticPath(pItem, pRoom, tCoord);
    sub_000000014027EAC0(pItem, pRoom, nX, nY);
    sub_00000001402AA0C0(pItem, pRoom);
    UNITROOM_RemoveUnitFromUpdateQueue(pItem);
    pItem->dwFlags |= 2;
    sub_000000014027F320(pItem, 3);
    ITEMS_SetInvPage(pItem, 0xFF);
    pItem->dwFlags |= 0x2000000;
    pItem->pItemData->dwActionStamp = sub_00000001403305A0(pGame, pItem);

    pItem->dwFlags |= 0x1000;
    D2GAME_UpdateClientsInRoomWithItem(pGame, pItem);
    pItem->dwFlags &= ~0x3000;

    if (pUnit)
    {
        QUESTS_ItemDropped(pGame, pUnit, pItem);
    }
}
