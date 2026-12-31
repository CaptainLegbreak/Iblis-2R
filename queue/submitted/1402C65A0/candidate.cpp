#include "D2Assert.h"

struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char pad000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2GameStrc;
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
};

// An item of the chronicle: what it is and when the player found it.
struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00: file index
    unsigned char n4;                       // 0x04: which set
    unsigned short n6;                      // 0x06: flags
    unsigned int n8;                        // 0x08: when, in minutes
};
struct Span_1402C65A0
{
    const Value12_14029DB30* pData;         // 0x00
    unsigned long long nCount;              // 0x08
};

#pragma pack(push, 1)
struct Entry_1402C65A0
{
    unsigned short nKey;                    // 0x00
    unsigned int nValue;                    // 0x02
    unsigned int nFlags;                    // 0x06
    unsigned char nSet;                     // 0x0A
};
struct Packet87_1402C65A0
{
    unsigned char nCmd;                     // 0x00
    unsigned char nKind;                    // 0x01
    int nPlayerId;                          // 0x02
    unsigned char nCount;                   // 0x06
    Entry_1402C65A0 aEntries[45];           // 0x07
};
#pragma pack(pop)

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, int bNoLookup)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bNoLookup)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = pPlayer;
    return pPlayer;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    return pUnit->pPlayerData->pClient;
}

// Sends a player's client the items its chronicle holds, 45 to a packet (0x87, kind 3).
// 0x00000001402C65A0
void sub_00000001402C65A0(D2UnitStrc* pUnit, const Span_1402C65A0* pItems)
{
    if (!pUnit)
        return;
    if (pUnit->dwUnitType != 0)
        return;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    if (!pClient)
        return;
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, 0);
    if (!pPlayer)
        return;
    const int nPlayerId = pPlayer->dwUnitId;
    const unsigned long long nItems = pItems->nCount;
    const unsigned long long nPackets = (int)nItems / 45 + (unsigned long long)((int)nItems % 45 != 0);
    for (unsigned long long nPacket = 0; nPacket < nPackets; ++nPacket)
    {
        Packet87_1402C65A0 tPacket = {};
        unsigned long long i = 0;
        tPacket.nCmd = 0x87;
        tPacket.nKind = 3;
        tPacket.nPlayerId = nPlayerId;
        const unsigned long long nLeft = nItems - nPacket * 45;
        const unsigned long long nCount = nLeft < 45 ? nLeft : 45;
        for (; i < nCount; ++i)
        {
            const Value12_14029DB30& tItem = pItems->pData[nPacket * 45 + i];
            tPacket.aEntries[i].nValue = tItem.n8;
            tPacket.aEntries[i].nSet = tItem.n4;
            tPacket.aEntries[i].nKey = (unsigned short)tItem.n0;
            tPacket.aEntries[i].nFlags = tItem.n6;
        }
        const int nSent = (unsigned char)i;
        tPacket.nCount = (unsigned char)nSent;
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket.aEntries[nSent]) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}
