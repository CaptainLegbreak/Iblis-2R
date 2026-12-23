// Iblis-Codex: LEVEL_AddClient (Source/D2Game/GAME/Level.cpp).
#include "D2Assert.h"
#include <cstring>

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0x15C];
    D2UnitStrc* pRoomNext;                 // 0x160
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char aPad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char aPad2A4[4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char aPad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char aPad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
};
struct D2DrlgLevelStrc
{
    char aPad00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char aPad00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                          // 0x10
    int nTileY;                          // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct Gap_14023D3A0
{
    void** pFirst;                          // 0x00
    void** pAssign;                         // 0x08
    void** pLast;                           // 0x10
};
struct Vector_14023D3A0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void** begin() { return pData; }
    void** end() { return pData + nSize; }
    Gap_14023D3A0 InsertGap(void** pPosition);   // 0x000000014023D3A0
};
struct D2ActiveRoomStrc
{
    char aPad00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char aPad20[0x48];
    Vector_14023D3A0 tClients;              // 0x68
    D2DrlgCoordsStrc tCoords;               // 0x80
    char aPadA0[8];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
#pragma pack(push, 1)
struct D2GSPacketSrv07
{
    unsigned char nHeader;                  // 0x00
    unsigned short nTileX;                  // 0x01
    unsigned short nTileY;                  // 0x03
    unsigned char nLevelId;                 // 0x05
};
#pragma pack(pop)
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
struct Target_14035EB80;
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nUnused);   // 0x00000001403AAEE0
void SUNITMSG_SendUnitToClient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403B8700

__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
__forceinline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
__forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom) 
{
    if (!pRoom)
    {
        // non-original: a loop that does nothing; it keeps the two coordinates from being read as one
        for (int nOnce = 1; nOnce; --nOnce)
        {
        }
        return 0;
    }
    return pRoom->data->pLevel->nLevelId;
}
__forceinline void D2GAME_SendPacket(D2ClientStrc* pClient, const void* pPacket, int nSize)
{
    if (pClient)
    {
        sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pClient));
        StringRange_14035EB80 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
        return;
    }
    D2_ASSERT(false);
}
__forceinline void D2GAME_PACKETS_SendPacket0x07(D2ClientStrc* pClient, int nLevelId, int nTileX, int nTileY)
{
    D2GSPacketSrv07 tPacket;
    tPacket.nHeader = 7;
    tPacket.nTileX = nTileX;
    tPacket.nTileY = nTileY;
    tPacket.nLevelId = nLevelId;
    D2GAME_SendPacket(pClient, &tPacket, sizeof(tPacket));
}
__forceinline void DUNGEON_CheckClients(D2ActiveRoomStrc* pRoom)
{
    for (void** p = pRoom->tClients.pData, ** pEnd = pRoom->tClients.pData + pRoom->tClients.nSize; p != pEnd; ++p)
        D2_ASSERT(*p);
}
__forceinline void DUNGEON_AddClientToRoom(D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient)
{
    DUNGEON_CheckClients(pRoom);
    void** pFirst = pRoom->tClients.pData;
    void** pLast = pRoom->tClients.pData + pRoom->tClients.nSize;
    while (pFirst != pLast)
    {
        void** const pMiddle = pFirst + (pLast - pFirst) / 2;
        if (*pMiddle < static_cast<void*>(pClient))
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    Gap_14023D3A0 tGap = pRoom->tClients.InsertGap(pFirst);
    if (tGap.pFirst == tGap.pAssign)
        *tGap.pAssign = pClient;
    else
        *tGap.pFirst = pClient;
    for (void* p : pRoom->tClients)
        D2_ASSERT(p);
}

__forceinline D2UnitStrc* UNITS_GetNextInRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

// Puts a client into a room: tells it the room, wakes the room's monsters for its first client and sends it the units there.
// 0x0000000140337450
void sub_0000000140337450(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient)
{
    D2_ASSERT(pRoom);
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    D2GAME_PACKETS_SendPacket0x07(pClient, DUNGEON_GetLevelIdFromRoom(pRoom), tCoords.nTileX, tCoords.nTileY);
    DUNGEON_AddClientToRoom(pRoom, pClient);
    if (pRoom->tClients.nSize <= 1)
    {
        for (D2UnitStrc* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
        {
            if (pUnit->dwUnitType == 1)
                sub_00000001403AAEE0(pGame, pUnit, 0);
        }
    }
    D2UnitStrc* pUnit = pRoom->pUnitFirst;
    D2UnitStrc* const pPlayer = CLIENTS_GetPlayerFromClient(pClient);
    while (pUnit)
    {
        if (pPlayer != pUnit)
            SUNITMSG_SendUnitToClient(pGame, pUnit, pClient);
        pUnit = UNITS_GetNextInRoom(pUnit);
    }
}
