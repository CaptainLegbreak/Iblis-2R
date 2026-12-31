#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
struct D2CorpseStrc
{
    int nUnk00;                             // 0x00
    unsigned int nUnitId;                   // 0x04
    int nUnk08;                             // 0x08
    D2CorpseStrc* pNext;                    // 0x10
};
struct D2InventoryStrc
{
    int dwSignature;                        // 0x00
    char pad04[0x4C];
    D2CorpseStrc* pFirstCorpse;             // 0x50
};
struct D2ClientStrc;
struct D2GameStrc
{
    char pad0000[0x138];
    D2ClientStrc* pClientList;              // 0x0138
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x268];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char pad274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char pad280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char pad2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
    char pad4E4[0x628 - 0x4E4];
    D2ClientStrc* pListNext;                // 0x628
};
#pragma pack(push, 1)
struct CorpsePacket_1402C0D60
{
    unsigned char nId;                      // 0x00
    unsigned char bAdd;                     // 0x01
    int nOwnerId;                           // 0x02
    unsigned int nCorpseId;                 // 0x06
};
#pragma pack(pop)
struct Range_140313930
{
    const void* pBegin;                     // 0x00
    const void* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, const Range_140313930* pRange);   // slot 5
};
struct Target_140313930;
extern char g_0000000141915830[];   // 0x0000000141915830
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_00000001403114B0(Target_140313930* pTarget, D2UnitStrc* pPlayer, D2ClientStrc* pClient);   // 0x00000001403114B0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void sub_00000001402C2120(const char* szLogName, D2ClientStrc* pTarget, D2ClientStrc* pSource);   // 0x00000001402C2120

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, bool bNoLookUp)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bNoLookUp)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
inline D2CorpseStrc* INVENTORY_GetFirstCorpse(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstCorpse;
}
inline int CORPSES_GetUnitId(D2CorpseStrc* pCorpse)
{
    return pCorpse ? pCorpse->nUnitId : -1;
}
template <class T> inline void SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    sub_00000001403147B0(reinterpret_cast<Target_140313930*>(pClient));
    Range_140313930 tRange = { &tPacket, &tPacket + 1 };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}
inline void SendCorpse(D2ClientStrc* pClient, D2UnitStrc* pOwner, int nCorpseId)
{
    CorpsePacket_1402C0D60 tPacket;
    tPacket.nId = 0x8E;
    tPacket.bAdd = 1;
    tPacket.nOwnerId = pOwner->id;
    tPacket.nCorpseId = nCorpseId;
    SendPacket(pClient, tPacket);
}

// Introduces a client that has just joined and the game's other clients to each other: the players, their corpses and
// what they have to share.
// 0x00000001402C0D60
void sub_00000001402C0D60(D2GameStrc* pGame, D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, false);
    D2_ASSERT(pPlayer);
    for (D2ClientStrc* pOther = pGame->pClientList; pOther; pOther = pOther->pListNext)
    {
        if (pOther == pClient)
            continue;
        D2UnitStrc* pOtherPlayer = CLIENTS_GetPlayer(pOther, false);
        if (!pOtherPlayer)
            continue;
        sub_00000001403114B0(reinterpret_cast<Target_140313930*>(pClient), pOtherPlayer, pOther);
        sub_00000001403114B0(reinterpret_cast<Target_140313930*>(pOther), pPlayer, pClient);
        D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_0000000140236970(pOtherPlayer));
        for (D2CorpseStrc* pCorpse = INVENTORY_GetFirstCorpse(pInventory); pCorpse; pCorpse = pCorpse->pNext)
        {
            int nCorpseId = CORPSES_GetUnitId(pCorpse);
            if (nCorpseId != -1)
                SendCorpse(pClient, pOtherPlayer, nCorpseId);
        }
    }
    sub_00000001403114B0(reinterpret_cast<Target_140313930*>(pClient), pPlayer, pClient);
    for (D2ClientStrc* pOther = pGame->pClientList; pOther; pOther = pOther->pListNext)
        if (pOther != pClient && CLIENTS_GetPlayer(pOther, false))
            sub_00000001402C2120("SrvSendClients", pClient, pOther);
}
