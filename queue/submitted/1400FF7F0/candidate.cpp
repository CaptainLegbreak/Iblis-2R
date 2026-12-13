#include "D2Assert.h"

struct PlayerData_1400FF7F0
{
    char pad0[0x78];
    int nValue;              // 0x78
};

struct Unit
{
    int type;          // 0x00
    char pad4[0x10 - 4];
    PlayerData_1400FF7F0* pPlayerData;   // 0x10
};

Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

#pragma pack(push, 1)
struct Packet_1400FF7F0
{
    unsigned char nHeader;   // 0x00
    int nValue;              // 0x01
};
#pragma pack(pop)

// Packet handler: stores the packet's value in the local player's data.
// 0x00000001400FF7F0
void sub_00000001400FF7F0(Packet_1400FF7F0* pPacket)
{
    int nValue = pPacket->nValue;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->type == 0);
    pPlayer->pPlayerData->nValue = nValue;
}
