#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2GameStrc
{
    char pad000[0x138];
    D2ClientStrc* pClientList;              // 0x138
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x28];
    char szName[0x270];                     // 0x02C
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x08];
    void* pSave;                            // 0x2B8
    char pad2C0[0x20];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char pad514[0x144];
    D2ClientStrc* pListNext;                // 0x658
};

void sub_0000000140312960(D2GameStrc* pGame, D2UnitStrc* pPlayer, char* pName, D2ClientStrc* pClient);   // 0x0000000140312960
void sub_000000014030A120(D2GameStrc* pGame, D2ClientStrc* pClient);   // 0x000000014030A120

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

__forceinline D2ClientStrc* FindClient_140312DB0(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
        if (pClient->nClientId == nClientId)
            return pClient;
    return nullptr;
}

// 0x0000000140312DB0
void sub_0000000140312DB0(D2GameStrc* pGame)
{
    D2_ASSERT(pGame);
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (D2UnitStrc* pPlayer = GetPlayer(pClient))
            sub_0000000140312960(pGame, pPlayer, pClient->szName, pClient);
    }
    D2ClientStrc* pNext;
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pNext)
    {
        pNext = pClient->pListNext;
        if (GetPlayer(pClient))
        {
            int nClientId = pClient->nClientId;
            while (FindClient_140312DB0(pGame, nClientId) && (pClient->dwFlags & 0x10) && pClient->pSave)
                sub_000000014030A120(pGame, pClient);
        }
    }
}
