// Resynchronises a client's player with its room. Shape from Iblis-Codex's CLIENTS_SynchronizePlayer
// (Clients.cpp) with CLIENTS_GetPlayerFromClient inlined; D2R drops the arena sync and passes the client first
// to the room change.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2ClientStrc
{
    char _unk0x00[0x26C];
    int dwUnitType;                                  // +0x26C
    int dwUnitId;                                    // +0x270
    char _unk0x274[0x4];
    D2UnitStrc* pPlayer;                             // +0x278
    char _unk0x280[0x30];
    D2GameStrc* pGame;                               // +0x2B0
    char _unk0x2B8[0x4];
    int nPlayerSyncCount;                            // +0x2BC
    D2ActiveRoomStrc* hRoom;                         // +0x2C0
    char _unk0x2C8[0x218];
    unsigned int dwFlags;                            // +0x4E0
};

typedef void(*StatListModifiedCallback)(D2UnitStrc*, int, int, D2UnitStrc*);

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void LEVEL_RemoveUnitsExceptClientPlayer(D2ActiveRoomStrc* hRoom, D2ClientStrc* pClient);   // 0x000000014048A120
void sub_000000014048A270(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x000000014048A270
void sub_00000001404F3AD0(D2UnitStrc* pUnit, int nStatId, int nValue, D2UnitStrc* pOwner);   // 0x00000001404F3AD0
void sub_00000001402F4A40(D2UnitStrc* pUnit, D2UnitStrc* pOwner, StatListModifiedCallback pfCallback);   // 0x00000001402F4A40
int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
void D2GAME_ITEMS_UpdateInventoryItems(D2GameStrc* pGame, D2UnitStrc* pPlayer, int a3, int a4);   // 0x0000000140470C90
void sub_0000000140078D20_DeleteLock(D2GameStrc* pGame, D2UnitStrc* pPlayer, int a3);   // 0x0000000140078D20
// iblis: differs identical-code-folded no-op; this caller passes (game, player, 1)
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_00000001405155C0(D2GameStrc* pGame, int nSourceLevelId, int nDestinationLevelId, D2UnitStrc* pPlayer);   // 0x00000001405155C0
void sub_0000000140502D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCurrentLevelId, int nDestLevelId);   // 0x0000000140502D00
void sub_00000001404871A0(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom);   // 0x00000001404871A0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0

static __forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
    {
        return pClient->pPlayer;
    }

    if (!pClient->pPlayer)
    {
        return nullptr;
    }

    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pClient->pGame, pClient->dwUnitType, pClient->dwUnitId);
    if (!pPlayer)
    {
        pClient->pPlayer = nullptr;
    }
    return pPlayer;
}

// 0x0000000140486970
void CLIENTS_SynchronizePlayer(D2GameStrc* pGame, D2ClientStrc* pClient)
{
#line 1765 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pGame);
#line 1766 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);
    if (!pGame || !pClient)
    {
        return;
    }

    D2ActiveRoomStrc* pClientRoom = pClient->hRoom;
    D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient);
    if (!pPlayer || !pClientRoom)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    LEVEL_RemoveUnitsExceptClientPlayer(pClientRoom, pClient);
    sub_000000014048A270(pGame, pClientRoom, pClient);
    sub_00000001402F4A40(pPlayer, pPlayer, sub_00000001404F3AD0);
    if (sub_000000014034FB00_TestFlag(pPlayer, 0x200000))
    {
        D2GAME_ITEMS_UpdateInventoryItems(pGame, pPlayer, 1, 1);
        sub_0000000140078D20_DeleteLock(pGame, pPlayer, 1);
    }

    ++pClient->nPlayerSyncCount;
    if (pClientRoom != pRoom)
    {
        const int nSourceLevelId = DUNGEON_GetLevelIdFromRoom(pClientRoom);
        const int nDestinationLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
        if (nSourceLevelId != nDestinationLevelId)
        {
            sub_00000001405155C0(pGame, nSourceLevelId, nDestinationLevelId, pPlayer);
            sub_0000000140502D00(pGame, pPlayer, nSourceLevelId, nDestinationLevelId);
        }
        sub_00000001404871A0(pClient, pRoom);
    }

    if (UNITS_GetRoom(pPlayer))
    {
        UNITROOM_RefreshUnit(pPlayer);
    }
}
