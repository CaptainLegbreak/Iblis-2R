// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

struct D2ClientStrc
{
    char unk0x000[0x29C];
    int nPlayerType;                        // 0x29C
    int nPlayerGUID;                        // 0x2A0
    char unk0x2A4[0x4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char unk0x2E8[0x228];
    unsigned char dwFlags;                  // 0x510
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x120];
    int dwFlagEx;                           // 0x124
    char unk0x128[0x8C];
    bool bSynchronize;                      // 0x1B4
};

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
void sub_000000014036C9D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036C9D0
void sub_0000000140339310(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient, int bUpdated);   // 0x0000000140339310
void sub_00000001403ADB20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient, int bUpdated);   // 0x00000001403ADB20
void sub_000000014038DAE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014038DAE0
void sub_000000014036EBB0(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036EBB0
void sub_000000014036E9C0(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036E9C0
void sub_000000014036F340(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036F340
void sub_00000001402CEE10(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001402CEE10

inline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nPlayerType, pClient->nPlayerGUID);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    return pUnit->dwFlagEx & dwFlag;
}

// Tells a client what changed on a unit: that it is new to the client's room, then whatever its type keeps up to date.
// 0x00000001402ECBD0
void SUNIT_UpdateUnitForClient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    D2_ASSERT(pUnit);
    const int nUnitType = pUnit->dwUnitType;
    int bUpdated = 0;
    if (UNITS_CheckFlagEx(pUnit, 0x10) && CLIENTS_GetPlayerFromClient(pClient) != pUnit)
    {
        if (nUnitType == 3 && !pUnit->bSynchronize)
            return;
        sub_000000014036C9D0(pGame, pUnit, pClient);
        bUpdated = 1;
    }
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_0000000140339310(pGame, pUnit, pClient, bUpdated);
        break;
    case 1:
        sub_00000001403ADB20(pGame, pUnit, pClient, bUpdated);
        break;
    case 2:
        if (UNITS_CheckFlagEx(pUnit, 0x1))
            sub_000000014038DAE0(pGame, pUnit, pClient);
        if (UNITS_CheckFlagEx(pUnit, 0x400))
            sub_000000014036EBB0(pUnit, pClient);
        if (UNITS_CheckFlagEx(pUnit, 0x100))
            sub_000000014036E9C0(pUnit, pClient);
        sub_000000014036F340(pUnit, pClient);
        break;
    case 4:
        if (UNITS_CheckFlagEx(pUnit, 0x1))
            sub_00000001402CEE10(pUnit, pClient);
        break;
    }
}
