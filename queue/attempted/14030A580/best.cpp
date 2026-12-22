// Finds a client by id and, if it is still listed in its game, runs 0x14030A300 for it; when the client's flag 0x20
// is set, sends it packet 0xB0 once for every client in the game.
#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x2DC];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char pad514[0x144];
    D2ClientStrc* pNextInGame;              // 0x658
    D2ClientStrc* pNextInHash;              // 0x660
};
struct D2GameStrc
{
    char pad000[0x138];
    D2ClientStrc* pClientList;              // 0x138
};

struct Slot_1400AEC30
{
    void* aEntries[8];                      // 0x00
};
extern Slot_1400AEC30 g_0000000141EDDBE0[0x20];   // 0x0000000141EDDBE0

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
    virtual void Flush(int nTarget);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Packet_14030A580
{
    unsigned char aBytes[4];
};
void sub_000000014030A300(int nClientId);   // 0x000000014030A300

__forceinline D2ClientStrc* FindClient(int nClientId)
{
    for (D2ClientStrc* pClient = (D2ClientStrc*)g_0000000141EDDBE0[(unsigned char)nClientId >> 3].aEntries[nClientId & 7]; pClient; pClient = pClient->pNextInHash)
    {
        if (pClient->nClientId == nClientId)
            return pClient;
    }
    return nullptr;
}

__forceinline bool IsInGame(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pNextInGame)
    {
        if (pClient->nClientId == nClientId)
            return true;
    }
    return false;
}

__forceinline D2ClientStrc* GetInGame(D2GameStrc* pGame, int nClientId)
{
    D2ClientStrc* pClient = pGame->pClientList;
    for (;;)
    {
        if (pClient->nClientId == nClientId)
            return pClient;
        pClient = pClient->pNextInGame;
        D2_ASSERT(pClient);
    }
}

// 0x000000014030A580
void sub_000000014030A580(int nClientId, Packet_14030A580 tPacket)
{
    D2ClientStrc* pClient = FindClient(nClientId);
    if (!pClient)
        return;
    D2GameStrc* pGame = pClient->pGame;
    if (!pGame || !pGame->pClientList || !IsInGame(pGame, nClientId))
        return;
    unsigned int dwFlags = GetInGame(pGame, nClientId)->dwFlags;
    sub_000000014030A300(nClientId);
    if (!(dwFlags & 0x20))
        return;
    for (D2ClientStrc* pEach = pGame->pClientList; pEach; pEach = pEach->pNextInGame)
    {
        tPacket.aBytes[0] = 0xB0;
        StringRange_14035EB80 tRange = { (const char*)&tPacket, (const char*)&tPacket + 1 };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(nClientId, &tRange);
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Flush(nClientId);
    }
}
