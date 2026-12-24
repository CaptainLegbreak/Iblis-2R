#include "D2Assert.h"
// Toggles an entry for the local player: when 0x1401251F0 accepts it, sends message 0x3C (the flag in the top bit)
// and applies it to the player's first or second list, stamping the player data with the current tick.

struct PlayerData_140125260
{
    char pad000[0x210];
    int nFirstTick;                     // 0x210
    int nSecondTick;                    // 0x214
};

struct Unit
{
    int type;                           // 0x00
    char pad04[0x0C];
    PlayerData_140125260* pPlayerData;  // 0x10
};

struct Settings_077F30
{
    char pad0[0x0C];
    int n0C;                            // 0x0C
    char pad10[0x08];
};

struct Unit_140249320;
struct Unit_1402493E0;

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

int sub_00000001401251F0(int id, int ownerId);   // 0x00000001401251F0
Unit* sub_000000014006B290(int);   // 0x000000014006B290
void sub_0000000140120D50(const void* pPacket, int nSize);   // 0x0000000140120D50
// iblis: differs the same parameters, under the types this unit uses
#pragma pack(push, 1)
struct Packet_140120D50
{
    unsigned char nCommand;
    int nArg1;
    int nArg2;
};
#pragma pack(pop)
inline void CLIENT_SendCommand(unsigned char nCommand, int nArg1, int nArg2)
{
    Packet_140120D50 tPacket;
    tPacket.nCommand = nCommand;
    tPacket.nArg1 = nArg1;
    tPacket.nArg2 = nArg2;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
void sub_0000000140249320(Unit_140249320* pUnit, int nId, int nValue);   // 0x0000000140249320
void sub_00000001402493E0(Unit_1402493E0* pUnit, int nId, int nValue);   // 0x00000001402493E0

// 0x0000000140125260
bool sub_0000000140125260(int nId, bool bFirst, int nOwnerId)
{
    bool bResult = sub_00000001401251F0(nId, nOwnerId) != 0;
    if (bResult)
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        CLIENT_SendCommand(0x3C, ((int)bFirst << 31) | nId, nOwnerId);
        D2_ASSERT(pPlayer);
        D2_ASSERT(pPlayer->type == 0);
        PlayerData_140125260* pPlayerData = pPlayer->pPlayerData;
        if (bFirst)
        {
            sub_0000000140249320((Unit_140249320*)pPlayer, nId, nOwnerId);
            if (pPlayerData)
                pPlayerData->nFirstTick = g_0000000141D22448->n0C;
        }
        else
        {
            sub_00000001402493E0((Unit_1402493E0*)pPlayer, nId, nOwnerId);
            if (pPlayerData)
                pPlayerData->nSecondTick = g_0000000141D22448->n0C;
        }
    }
    return bResult;
}
