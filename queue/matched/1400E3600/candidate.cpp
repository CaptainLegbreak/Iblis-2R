#include "D2Assert.h"

struct PlayerData_1400E3600
{
    char pad0[0x78];
    int nValue;              // 0x78
};

struct Unit
{
    int type;          // 0x00
    char pad4[0x10 - 4];
    PlayerData_1400E3600* pPlayerData;   // 0x10
};

Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

#pragma pack(push, 1)
struct Packet_1400E3600
{
    unsigned char nHeader;   // 0x00
    int nValue;              // 0x01
};
#pragma pack(pop)

// Packet handler: stores the packet's value in the local player's data.
// 0x00000001400E3600
void sub_00000001400E3600(Packet_1400E3600* pPacket)
{
    int nValue = pPacket->nValue;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->type == 0);
    pPlayer->pPlayerData->nValue = nValue;
}
