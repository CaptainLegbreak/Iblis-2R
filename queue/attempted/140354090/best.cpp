// Ends every player's interaction with a unit: players in the rooms near it (when asked) and every client's player
// whose interaction target is the unit get it closed, and the ones near it are told with packet 0x62.
#include "D2Assert.h"

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char pad514[0x658 - 0x514];
    D2ClientStrc* pListNext;                // 0x658
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
    int nInteractGUID;                      // 0xF8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0xD8 - 0x18];
    D2GameStrc* pGame;                      // 0x0D8
    char unk0xE0[0x160 - 0xE0];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2GameStrc
{
    char unk0x000[0x138];
    D2ClientStrc* pClientList;              // 0x138
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char pad0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char pad0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

#pragma pack(push, 1)
struct D2GSPacketSrv62_140354090
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    int nUnitGUID;                          // 0x02
    unsigned char nUnk;                     // 0x06
};
#pragma pack(pop)

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
void sub_0000000140329E80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPlayer, int nArg4);   // 0x0000000140329E80

// The helpers defined inline have no call here: the link inlined them.
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
__forceinline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
template<class T>
inline void D2GAME_SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}

inline void D2GAME_PACKETS_SendPacket0x62(D2UnitStrc* pPlayer, unsigned char nType, int nUnitGUID, unsigned char nUnk)
{
    D2GSPacketSrv62_140354090 tPacket;
    tPacket.nHeader = 0x62;
    tPacket.nType = nType;
    tPacket.nUnitGUID = nUnitGUID;
    tPacket.nUnk = nUnk;
    D2GAME_SendPacket(SUNIT_GetClient(pPlayer), tPacket);
}

// 0x0000000140354090
void sub_0000000140354090(D2UnitStrc* pUnit, bool bNearby)
{
    if (bNearby)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        D2_ASSERT(pRoom);
        const unsigned int nNumRooms = pRoom->nNumRooms;
        D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
        for (unsigned int i = 0; i < nNumRooms; ++i)
        {
            D2ActiveRoomStrc* pNear = ppRoomList[i];
            D2_ASSERT(pNear);
            for (D2UnitStrc* pOther = pNear->pUnitFirst; pOther; pOther = pOther->pRoomNext)
            {
                if (pOther->dwUnitType != 0)
                    continue;
                D2ClientStrc* pClient = pOther->pPlayerData->pClient;
                if (!pClient || pClient->pPlayer != pOther)
                    continue;
                if (pOther->pPlayerData->nInteractGUID != UNITS_GetUnitId(pUnit))
                    continue;

                sub_0000000140329E80(pOther->pGame, pUnit, pOther, 0);
                D2GAME_PACKETS_SendPacket0x62(pOther, 1, UNITS_GetUnitId(pUnit), 0);
            }
        }
    }

    D2_ASSERT(pUnit);
    D2GameStrc* pGame = pUnit->pGame;
    D2ClientStrc* pClient = pGame->pClientList;
    if (!pClient)
        return;
    D2ClientStrc* pNext = pClient->pListNext;
    while (true)
    {
        D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient);
        if (pPlayer && UNITS_GetPlayerData(pPlayer)->nInteractGUID == pUnit->id)
            sub_0000000140329E80(pPlayer->pGame, pUnit, pPlayer, 0);
        pClient = pNext;
        if (!pClient)
            break;
        pNext = pClient->pListNext;
    }
}
