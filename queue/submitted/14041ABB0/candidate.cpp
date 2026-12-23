// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc
{
    char unk0x00[0x08];
    int id;                                 // 0x08
};
struct D2ClientStrc;
struct D2GameStrc
{
    char unk0x00[0x138];
    D2ClientStrc* pClientList;              // 0x138
};

struct D2ArrayStrc_14041B1A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct D2TradeStrc_14041B1A0
{
    int nTradeId;                           // 0x00
    int unk0x04;                            // 0x04
    int nUnitGUID;                          // 0x08
    unsigned long long unk0x10;             // 0x10
    D2ArrayStrc_14041B1A0 aItems[4];        // 0x18

    __forceinline void Reset()
    {
        nTradeId = 0;
        unk0x04 = 0;
        nUnitGUID = -1;
        unk0x10 = 0;
        aItems[0].nSize = 0;
        aItems[1].nSize = 0;
        aItems[2].nSize = 0;
        aItems[3].nSize = 0;
    }
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x04[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char unk0x2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char unk0x2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char unk0x514[0x144];
    D2ClientStrc* pListNext;                // 0x658
    char unk0x660[0x88];
    D2TradeStrc_14041B1A0 tTrade;           // 0x6E8
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0

__forceinline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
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

// Finds the client whose trade has the given id and names this player as its partner; true when that client's player
// is in the game.
// 0x000000014041ABB0
bool sub_000000014041ABB0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pUnit, int nTradeId, D2TradeStrc_14041B1A0** ppTrade, D2ClientStrc** ppClient, D2UnitStrc** ppUnit)
{
    if (!nTradeId)
        return false;
    int nUnitGUID = -1;
    if (pUnit)
        nUnitGUID = pUnit->id;
    bool bFound = false;
    for (D2ClientStrc* pOther = pGame->pClientList; pOther; pOther = pOther->pListNext)
    {
        if (pOther == pClient)
            continue;
        D2TradeStrc_14041B1A0* pTrade = &pOther->tTrade;
        if (pTrade->nUnitGUID == nUnitGUID && pTrade->nTradeId == nTradeId)
        {
            D2_ASSERT(!bFound);
            bFound = true;
            D2_ASSERT(pOther);
            D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pOther);
            *ppUnit = pPlayer;
            if (!pPlayer)
            {
                *ppTrade = nullptr;
                *ppClient = nullptr;
            }
            else
            {
                *ppTrade = pTrade;
                *ppClient = pOther;
            }
        }
    }
    return bFound && *ppClient && CLIENTS_GetPlayer(*ppClient);
}
