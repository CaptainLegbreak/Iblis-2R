#include "D2Assert.h"
#include <cstring>

struct D2UnitStrc;
struct D2ClientStrc;
struct D2GameStrc
{
    char pad0000[0x138];
    D2ClientStrc* pClientList;              // 0x0138
    char pad0140[0x5800 - 0x140];
    unsigned long long nLastSaveTime;       // 0x5800
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int nState;                             // 0x004
    char pad008[8];
    unsigned long long p10;                 // 0x010
    unsigned long long n18;                 // 0x018
    char pad020[0x24C];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char pad274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char pad280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char pad2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
    char pad4E4[0x628 - 0x4E4];
    D2ClientStrc* pListNext;                    // 0x628
    D2ClientStrc* pNextInTable;            // 0x630
};
extern D2ClientStrc* g_0000000141DEE980[256];   // 0x0000000141DEE980
#pragma pack(push, 1)
struct ClientEventPacket_1402C1710
{
    unsigned char nId;                      // 0x00
    unsigned char nSize;                    // 0x01
    unsigned char nEvent;                   // 0x02
    int nUnitId;                            // 0x03
    unsigned char b07;                      // 0x07
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned short w20;                     // 0x20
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
    virtual void Disconnect(int nClientId);                            // slot 6
};
extern char g_0000000141915830[];   // 0x0000000141915830
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_00000001402C9DD0(D2GameStrc* pGame);   // 0x00000001402C9DD0
struct Target_140313930;
struct Record_140311430;
void sub_00000001402F48B0(Target_140313930* pClient, const Record_140311430* pPacket);   // 0x00000001402F48B0
void sub_00000001402E9170(D2GameStrc* pGame, int nClientId);   // 0x00000001402E9170
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();   // 0x000000014154E448

inline int CLIENTS_GetBucket(const int& nClientId)
{
    return nClientId & 0xFF;
}
inline D2ClientStrc* CLIENTS_GetClient(int nClientId)
{
    int nBucket = CLIENTS_GetBucket(nClientId);
    for (D2ClientStrc* pClient = g_0000000141DEE980[nBucket]; pClient; pClient = pClient->pNextInTable)
        if (pClient->nClientId == nClientId)
            return pClient;
    return nullptr;
}
inline D2GameStrc* CLIENTS_GetGame(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    return pClient->pGame;
}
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
// Saves the players of a client's game when the client has one of its own.
inline void GAME_SavePlayers(int nClientId)
{
    D2ClientStrc* pClient = CLIENTS_GetClient(nClientId);
    D2_ASSERT(pClient);
    D2GameStrc* pGame = CLIENTS_GetGame(pClient);
    D2_ASSERT(pGame);
    if (CLIENTS_GetPlayer(pClient, false))
    {
        CLIENTS_GetPlayer(pClient, false);
        sub_00000001402C9DD0(pGame);
        pGame->nLastSaveTime = GetTickCount64();
    }
}
inline void GAME_SendToClients(D2GameStrc* pGame, const void* pPacket)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
        if (pClient->nState == 4)
            sub_00000001402F48B0(reinterpret_cast<Target_140313930*>(pClient), static_cast<const Record_140311430*>(pPacket));
}
inline IEventSink_140313930* GetNetwork()
{
    return reinterpret_cast<IEventSink_140313930*>(g_0000000141915830);
}
inline void SendByte(int nClientId, unsigned char nMessage)
{
    unsigned char aMessage[1] = { nMessage };
    Range_140313930 tRange = { aMessage, aMessage + 1 };
    GetNetwork()->Send(nClientId, &tRange);
}
inline void DropConnection(int nClientId)
{
    SendByte(nClientId, 0xB0);
    GetNetwork()->Disconnect(nClientId);
}

// Takes a client out of its game: saves the players, tells the other clients that it left, removes it and closes its
// connection.
// 0x00000001402C1710
void sub_00000001402C1710(int nClientId)
{
    D2ClientStrc* pClient = CLIENTS_GetClient(nClientId);
    if (pClient)
    {
        GAME_SavePlayers(nClientId);
        D2GameStrc* pGame = CLIENTS_GetGame(pClient);
        D2_ASSERT(pGame);
        if (CLIENTS_GetPlayer(pClient, false) && pClient->nState >= 4)
        {
            unsigned long long n10 = pClient->p10;
            unsigned long long n18 = pClient->n18;
            ClientEventPacket_1402C1710 tPacket = {};
            tPacket.nId = 0x5A;
            tPacket.nSize = 3;
            tPacket.nEvent = 4;
            tPacket.nUnitId = 0;
            tPacket.n08 = n18;
            tPacket.n18 = n10;
            GAME_SendToClients(pGame, &tPacket);
        }
        sub_00000001402E9170(pGame, nClientId);
    }
    DropConnection(nClientId);
}
