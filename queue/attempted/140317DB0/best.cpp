#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc;

struct PlayerData_140317DB0
{
    char pad00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    PlayerData_140317DB0* pPlayerData;      // 0x010
    char pad018[0x10C];
    unsigned int dwFlags;                   // 0x124
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
struct Target_14035EB80;
void sub_000000014035D020(Target_14035EB80* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag);   // 0x000000014035D020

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
};

__forceinline D2UnitStrc* GetPlayer(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

// Tells the client about an item that has come to rest on the ground: dropped now, or already there.
// 0x0000000140317DB0
void sub_0000000140317DB0(D2UnitStrc* pItem, D2ClientStrc* pClient)
{
    D2_ASSERT(pItem);
    if (!(pItem->dwFlags & 0x10) && pItem->dwMode == 3)
    {
        D2UnitStrc* const pPlayer = GetPlayer(pClient);
        if (pItem->dwFlags & 0x1000)
        {
            D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0 && pPlayer->pPlayerData->pClient == pClient);
            sub_000000014035D020(reinterpret_cast<Target_14035EB80*>(pClient), pItem, 2, 0, 0);
        }
        else
        {
            D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0 && pPlayer->pPlayerData->pClient == pClient);
            sub_000000014035D020(reinterpret_cast<Target_14035EB80*>(pClient), pItem, 3, 0, 0);
        }
    }
}
