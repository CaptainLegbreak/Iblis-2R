// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};

struct Game_1403C2B40
{
    char unk0x00[0x138];
    D2ClientStrc* pClientList;              // 0x138
    char unk0x140[0x20F0];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

static D2UnitStrc** sub_000000014032BC10(int nUnitType, Game_1403C2B40* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps the id in r8d across the call: the link knew the callee leaves it alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, Game_1403C2B40* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct IEventSink_140311430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, struct StringRange_140311430* pData);
};
struct StringRange_140311430
{
    const char* pBegin;
    const char* pEnd;
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct D2ArrayStrc_1403C2BB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct D2TradeIdStrc
{
    int nValue;
};
struct D2TradeStrc_1403C2BB0
{
    int nTradeId;                           // 0x00
    int unk0x04;                            // 0x04
    int nUnitGUID;                          // 0x08
    int unk0x0C;                            // 0x0C
    int unk0x10;                            // 0x10
    int unk0x14;
    D2ArrayStrc_1403C2BB0 aItems[4];        // 0x18

    __forceinline void Reset()
    {
        nTradeId = 0;
        unk0x04 = 0;
        nUnitGUID = -1;
        unk0x10 = 0;
        unk0x14 = 0;
        aItems[0].nSize = 0;
        aItems[1].nSize = 0;
        aItems[2].nSize = 0;
        aItems[3].nSize = 0;
    }
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x04[0x268];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char unk0x2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x2B0[0x30];
    Game_1403C2B40* pGame;                      // 0x2B0
    char unk0x2E8[0x228];
    unsigned int dwFlags;                   // 0x4E0
    char unk0x514[0x144];
    D2ClientStrc* pListNext;                // 0x628
    char unk0x660[0x88];
    D2TradeStrc_1403C2BB0 tTrade;           // 0x6B8
};
void D2GAME_PACKETS_SendPacket(D2ClientStrc* pClient);   // 0x00000001403147B0
void sub_00000001403C2B40(Game_1403C2B40* pGame, D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001403C2B40
void sub_00000001403C2A50(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403C2A50
// iblis: differs the same object under the type this unit uses
void sub_000000014032D800(Game_1403C2B40* pGame, void (*pfnCallback)(Game_1403C2B40*, D2UnitStrc*, D2UnitStrc*), D2UnitStrc* pUnit);   // 0x000000014032D800
// iblis: differs the same object under the type this unit uses
void sub_00000001403C27B0(Game_1403C2B40* pGame, D2UnitStrc* pUnit);   // 0x00000001403C27B0

D2UnitStrc* sub_000000014032BC80(Game_1403C2B40* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
// iblis: differs the same object under the type this unit uses

__forceinline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

// Finds the client whose trade has the given id and names this player as its partner; true when that client's player
// is in the game.
// 0x00000001403C25C0
static __declspec(noinline) bool sub_00000001403C25C0(Game_1403C2B40* pGame, D2ClientStrc* pClient, D2UnitStrc* pUnit, int nTradeId, D2TradeStrc_1403C2BB0** ppTrade, D2ClientStrc** ppClient, D2UnitStrc** ppUnit)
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
        D2TradeStrc_1403C2BB0* pTrade = &pOther->tTrade;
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

inline D2UnitStrc* SUNIT_GetServerUnit(Game_1403C2B40* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

#pragma pack(push, 1)
struct D2TradePacketStrc
{
    unsigned char nHeader;                  // 0x00
    unsigned char nAction;                  // 0x01
    int nTradeId;                           // 0x02
};
#pragma pack(pop)

inline void CLIENTS_SendPacket(D2ClientStrc* pClient, const D2TradePacketStrc* pPacket)
{
    if (pClient)
    {
        D2GAME_PACKETS_SendPacket(pClient);
        StringRange_140311430 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket + 1) };
        reinterpret_cast<IEventSink_140311430*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Ends a player's trade: tells both clients, gives back what lies on the table and clears both sides.
// 0x00000001403C2BB0
int sub_00000001403C2BB0(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient, D2TradeStrc_1403C2BB0* pTrade, unsigned char nReason)
{
    if (!pTrade->nTradeId)
        return 0;
    const unsigned char nAction = 2 * (nReason + 1);
    {
        D2TradePacketStrc tPacket;
        tPacket.nHeader = 0x2E;
        tPacket.nAction = nAction;
        tPacket.nTradeId = pTrade->nTradeId;
        CLIENTS_SendPacket(pClient, &tPacket);
    }
    D2ClientStrc* pPartnerClient = nullptr;
    D2TradeStrc_1403C2BB0* pPartnerTrade = nullptr;
    D2UnitStrc* pPartner = nullptr;
    bool bFound = false;
    if (pTrade->nTradeId && pTrade->nUnitGUID != -1)
    {
        D2UnitStrc* pUnitFound = SUNIT_GetServerUnit(pGame, 0, pTrade->nUnitGUID);
        if (pUnitFound)
        {
            D2ClientStrc* pUnitClient = UNITS_GetClient(pUnitFound);
            if (pUnitClient)
            {
                pPartner = pUnitFound;
                pPartnerClient = pUnitClient;
                pPartnerTrade = &pUnitClient->tTrade;
                bFound = true;
            }
        }
    }
    if (!bFound)
        bFound = sub_00000001403C25C0(pGame, pClient, pUnit, pTrade->nTradeId, &pPartnerTrade, &pPartnerClient, &pPartner);
    if (bFound)
    {
        if (!pPartnerTrade->nTradeId)
            pPartnerTrade->nTradeId = pTrade->nTradeId;
        D2TradePacketStrc tPacket;
        tPacket.nHeader = 0x2E;
        tPacket.nAction = nAction;
        tPacket.nTradeId = pPartnerTrade->nTradeId;
        CLIENTS_SendPacket(pPartnerClient, &tPacket);
        sub_00000001403C2B40(pGame, pUnit, pPartner);
        pPartnerClient->tTrade.Reset();
    }
    else
    {
        sub_000000014032D800(pGame, sub_00000001403C2A50, pUnit);
        sub_00000001403C27B0(pGame, pUnit);
    }
    D2TradeStrc_1403C2BB0* pOwnTrade = &pClient->tTrade;
    pOwnTrade->aItems[0].nSize = 0;
    pOwnTrade->aItems[1].nSize = 0;
    pOwnTrade->aItems[2].nSize = 0;
    pOwnTrade->aItems[3].nSize = 0;
    pOwnTrade->nTradeId = 0;
    pOwnTrade->unk0x04 = 0;
    pOwnTrade->nUnitGUID = -1;
    pOwnTrade->unk0x10 = 0;
    pOwnTrade->unk0x14 = 0;
    return 0;
}
