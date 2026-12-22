#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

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
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x68 - 0x44];
    D2ClientStrc** ppClients;               // 0x68
    unsigned long long nClients;            // 0x70

    D2ClientStrc** begin() const { return ppClients; }
    D2ClientStrc** end() const { return ppClients + nClients; }
};

inline void ValidateClients(D2ActiveRoomStrc* pRoom)
{
    for (D2ClientStrc** pp = pRoom->ppClients; pp != pRoom->ppClients + pRoom->nClients; ++pp)
        D2_ASSERT(*pp);
}
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

typedef void* (*ClientCallback_1404146C0)(void* pArg, D2UnitStrc* pUnit, D2UnitStrc* pPlayer, void* pData);

// Calls fn for the player of every client in the rooms around the unit's room until one returns non-null, and
// returns that (null when none does).
// 0x00000001404146C0
void* sub_00000001404146C0(void* pArg, D2UnitStrc* pUnit, void* pData, ClientCallback_1404146C0 fn)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return nullptr;
    unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i, ++ppRooms)
    {
        D2ActiveRoomStrc* pNear = *ppRooms;
        D2_ASSERT(pNear);
        ValidateClients(pNear);
        D2ActiveRoomStrc* const& pCur = pNear;
        unsigned long long nClients = pCur->nClients;
        D2ClientStrc** ppClients = pCur->ppClients;
        for (unsigned long long j = 0; j < nClients; ++j)
        {
            D2ClientStrc* pClient = ppClients[j];
            D2_ASSERT(pClient);
            D2UnitStrc* pPlayer = GetPlayer(pClient);
            if (pPlayer)
            {
                void* pResult = fn(pArg, pUnit, pPlayer, pData);
                if (pResult)
                    return pResult;
            }
        }
    }
    return nullptr;
}
