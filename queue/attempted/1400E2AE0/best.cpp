#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Holder_1401F80B0;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x20 - 0x0C];
    Holder_1401F80B0* pDrlg;                // 0x020
    char pad028[0x1BD - 0x28];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
#pragma pack(push, 1)
struct Packet_1400E2AE0
{
    unsigned char nId;                      // 0x00
    int nX;                                 // 0x01
    int nY;                                 // 0x05
    unsigned char nValue;                   // 0x09
};
#pragma pack(pop)
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Source_140252710;
void sub_0000000140252520(unsigned char,Source_140252710*,void*,int,int,int);   // 0x0000000140252520
void sub_000000014006C630();   // 0x000000014006C630
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void ITEM_RefreshEquippedItems(D2UnitStrc* pUnit);   // 0x00000001400A7280

inline Unit* GetPlayer()
{
    return sub_000000014006B290(g_PlayerIndex);
}
inline D2ActiveRoomStrc* GetPlayerRoom()
{
    Unit* pPlayer = GetPlayer();
    return pPlayer ? UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pPlayer)) : nullptr;
}
inline unsigned int UNITS_GetVersion(Unit* pUnit)
{
    return !pUnit ? 0 : pUnit->nItemsTxtVersion;
}
inline unsigned char GetPlayerVersion()
{
    if (GetPlayer())
        return UNITS_GetVersion(GetPlayer());
    return g_0000000141C78ABF;
}
inline void RefreshPlayerItems()
{
    Unit* pPlayer = GetPlayer();
    if (pPlayer)
    {
        Unit* pFound = CLIENT_FindUnit(pPlayer->id, static_cast<unsigned char>(pPlayer->dwUnitType));
        if (pFound)
            ITEM_RefreshEquippedItems(reinterpret_cast<D2UnitStrc*>(pFound));
    }
}

// Has the map take the change in, then sets the objects and the player's items up again.
// 0x00000001400E2AE0
void sub_00000001400E2AE0(const Packet_1400E2AE0* pPacket)
{
    const int nX = pPacket->nX;
    const int nY = pPacket->nY;
    Unit* pPlayer = GetPlayer();
    D2_ASSERT(pPlayer);
    if (g_0000000141C790A8 != pPlayer->pDrlg)
        return;
    const int nValue = pPacket->nValue;
    D2ActiveRoomStrc* pRoom = GetPlayerRoom();
    Holder_1401F80B0* pDrlg = g_0000000141C790A8;
    sub_0000000140252520(GetPlayerVersion(), reinterpret_cast<Source_140252710*>(pDrlg), pRoom, nX, nY, nValue);
    sub_000000014006C630();
    RefreshPlayerItems();
}
