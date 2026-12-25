#include "D2Assert.h"
#pragma pack(push, 1)
struct Packet_1400DE430
{
    unsigned char nId;                      // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
    unsigned char nLevel;                   // 0x05
};
#pragma pack(pop)
struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
void sub_00000001401F77E0(unsigned char nVersion, Holder_1401F80B0* pDrlg, int nLevel, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x00000001401F77E0

// Tells the map about the room the message names, seen from the room the player is in.
// 0x00000001400DE430
void sub_00000001400DE430(const Packet_1400DE430* pPacket)
{
    int nX = pPacket->nX;
    int nY = pPacket->nY;
    D2_ASSERT(g_0000000141C790A8);
    unsigned char nVersion = g_0000000141C78ABF;
    D2ActiveRoomStrc* pRoom = nullptr;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        pRoom = UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pPlayer));
        nVersion = pPlayer->nItemsTxtVersion;
    }
    sub_00000001401F77E0(nVersion, g_0000000141C790A8, pPacket->nLevel, nX, nY, pRoom);
}
