// Ties a client to its player unit: copies the unit's type and id into the client and keeps the unit, points the
// player's data at the client, copies the client's name into the player, hands the player to the game's list at
// +0x1A8 and puts the player into animation mode 1.
#include "D2Assert.h"

struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[4];
    unsigned int id;                        // 0x08
    char unk0x0C[4];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

struct D2ClientStrc
{
    char unk0x00[0x2C];
    char szName[0x29C - 0x2C];              // 0x2C
    int nUnitType;                          // 0x29C
    unsigned int nUnitId;                   // 0x2A0
    char unk0x2A4[4];
    D2UnitStrc* pPlayer;                    // 0x2A8
};

struct D2GameStrc
{
    char unk0x00[0x1A8];
    char tPlayerList[1];                    // 0x1A8
};

void sub_00000001402819F0(D2UnitStrc* pUnit, const char* szName);   // 0x00000001402819F0
// iblis: differs the verified unit names its own stand-in unit type; same pointer argument
void sub_0000000140376600(D2UnitStrc* pUnit, void* pList);   // 0x0000000140376600
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320

// 0x0000000140312F30
void sub_0000000140312F30(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pPlayer)
    {
        pClient->nUnitType = pPlayer->dwUnitType;
        pClient->nUnitId = pPlayer->id;
        pClient->pPlayer = pPlayer;
    }
    else
        pClient->pPlayer = nullptr;
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    pPlayer->pPlayerData->pClient = pClient;
    sub_00000001402819F0(pPlayer, pClient->szName);
    sub_0000000140376600(pPlayer, pGame->tPlayerList);
    UNITS_ChangeAnimMode(pPlayer, 1);
}
