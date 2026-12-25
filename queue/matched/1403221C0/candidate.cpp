#include "D2Assert.h"
#include <string.h>

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct D2ClientStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};
struct D2GameStrc
{
    char unk0x000[0x138];
    D2ClientStrc* pClientList;              // 0x138
    char unk0x140[0x170 - 0x140];
    int frame;                              // 0x170
    char unk0x174[0x17740 - 0x174];
    int bInClientMessage;                   // 0x17740
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x004[0x26C - 0x04];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char unk0x274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char unk0x2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
    unsigned long long nTimeout;            // 0x4E8
    char unk0x4F0[0x628 - 0x4F0];
    D2ClientStrc* pListNext;                // 0x628
    D2ClientStrc* pNextInTable;             // 0x630
    char unk0x638[0x764 - 0x638];
    unsigned char aQueued[0x208];           // 0x764
    int nQueuedSize;                        // 0x96C
    int nQueuedFrame;                       // 0x970
    unsigned char nQueuedWait;              // 0x974
};
extern D2ClientStrc* g_0000000141DEE980[256];   // 0x0000000141DEE980
// iblis: differs the table of clients by the low byte of their id, seen as the clients it holds

struct UIntHashNode_14007C1C0;
struct Iterator_140087520
{
    UIntHashNode_14007C1C0* pNode;          // 0x00
    UIntHashNode_14007C1C0** ppBucket;      // 0x08
    UIntHashNode_14007C1C0** ppEnd;         // 0x10
};
struct InsertResult_140087520
{
    Iterator_140087520 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_140087520
{
    InsertResult_140087520 sub_0000000140087520(const unsigned int& nKey);   // 0x0000000140087520
};
extern HashSet_140087520 g_0000000141901180;   // 0x0000000141901180
// iblis: differs the set of clients with a queued message, seen as the set it is

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
int sub_000000014030C640(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pMessage, int nSize);   // 0x000000014030C640

// What to call when the message has to wait: an object in place, or a pointer to one with its low bit set.
struct IGameCallback
{
    virtual void Slot0();
    virtual void Call(D2GameStrc* const& pGame);
};
struct GameCallback
{
    unsigned long long nTagged;             // 0x00

    bool IsRemote() const { return (nTagged & 1) != 0; }
    unsigned long long Address() const { return nTagged & ~1ull; }

    IGameCallback* Impl()
    {
        if (!IsRemote())
            return reinterpret_cast<IGameCallback*>(this);
        return reinterpret_cast<IGameCallback*>(Address());
    }
    explicit operator bool() { return Impl() != nullptr; }
    void operator()(D2GameStrc* pGame)
    {
        D2_ASSERT(Impl());
        Impl()->Call(pGame);
    }
};

inline bool GAME_HasClient(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (pClient->nClientId == nClientId)
            return true;
    }
    return false;
}

inline D2ClientStrc* CLIENTS_FindInTable(int nClientId)
{
    for (D2ClientStrc* pClient = g_0000000141DEE980[nClientId & 0xFF]; pClient; pClient = pClient->pNextInTable)
    {
        if (pClient->nClientId == nClientId)
            return pClient;
    }
    return nullptr;
}

inline D2GameStrc* GAME_GetFromClientId(int nClientId)
{
    D2ClientStrc* pClient = CLIENTS_FindInTable(nClientId);
    D2GameStrc* pGame = nullptr;
    if (pClient)
    {
        if (pClient->pGame && GAME_HasClient(pClient->pGame, nClientId))
            pGame = pClient->pGame;
    }
    return pGame;
}

inline D2ClientStrc* CLIENTS_GetFromId(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (pClient->nClientId == nClientId)
            return pClient;
    }
    return nullptr;
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, int bAny)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bAny)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = pPlayer;
    return pPlayer;
}

inline int CLIENTS_GetId(D2ClientStrc* pClient)
{
    return pClient->nClientId;
}

inline void CLIENTS_QueueMessage(D2ClientStrc* pClient, const unsigned char* pMessage, int nSize, int nFrame)
{
    if (nSize < 0 || nSize > sizeof(pClient->aQueued))
        return;
    memcpy(pClient->aQueued, pMessage, nSize);
    pClient->nQueuedSize = nSize;
    pClient->nQueuedFrame = nFrame;
    pClient->nQueuedWait = 0x19;
    const unsigned int nId = CLIENTS_GetId(pClient);
    g_0000000141901180.sub_0000000140087520(nId);
}

// Handles a message of a client: runs it for the client's player, and keeps it for later when the player can't act yet.
// 0x00000001403221C0
void sub_00000001403221C0(unsigned char* pMessage, int nSize, bool bQueued, GameCallback& fnWait)
{
    const int nClientId = *reinterpret_cast<int*>(pMessage);
    unsigned char* pData = pMessage + 4;
    D2GameStrc* pGame = GAME_GetFromClientId(nClientId);
    if (!pGame)
        return;
    D2ClientStrc* pClient = CLIENTS_GetFromId(pGame, nClientId);
    D2_ASSERT(pClient);
    if (!bQueued)
        pClient->nTimeout = GetTickCount64();
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, 0);
    if (!pPlayer)
        return;
    D2_ASSERT(pPlayer->dwUnitType == 0);
    pGame->bInClientMessage = 1;
    const int nResult = sub_000000014030C640(pGame, pPlayer, pData, nSize);
    pGame->bInClientMessage = 0;
    if (!CLIENTS_GetFromId(pGame, nClientId))
        return;
    if (nResult == 4)
    {
        if (fnWait)
            fnWait(pGame);
        else
            CLIENTS_QueueMessage(pClient, pMessage, nSize + 4, pGame->frame);
    }
    else
        pClient->nQueuedWait = 0;
}
