// Takes up a client's queued message again: the client leaves the list of waiting ones, and its message runs once more with
// a callback that puts the client back on the list when the player still can't act.
#include <cstring>
#include <new>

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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
typedef void (*FreeFn14005EF70)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl14005EF70 { void* apSlots[4]; FreeFn14005EF70 pfnFree; };
struct GrowArray_1400D6190;
void sub_0000000140322420(GrowArray_1400D6190* pArray, const int& nValue);   // 0x0000000140322420
extern void* g_0000000141645EE8[];   // 0x0000000141645EE8

// What to call when the message has to wait: an object in place, or a pointer to one with its low bit set.
struct IGameCallback
{
    virtual void Destroy(int nFlags);
    virtual void Call(D2GameStrc* const& pGame);
};
// Puts the client back on the list of waiting ones.
struct WaitAgain_140322000
{
    int nClientId;                          // 0x00
    GrowArray_1400D6190* pWaiting;          // 0x08
};
struct WaitAgainHolder_140322000
{
    void** pVtbl;                           // 0x00
    WaitAgain_140322000 tCall;              // 0x08

    __forceinline WaitAgainHolder_140322000(WaitAgain_140322000&& t) : pVtbl(g_0000000141645EE8), tCall(static_cast<WaitAgain_140322000&&>(t)) {}
};
struct GameCallback
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline GameCallback(WaitAgain_140322000&& t) { new (this) WaitAgainHolder_140322000(static_cast<WaitAgain_140322000&&>(t)); }
    __forceinline ~GameCallback()
    {
        IGameCallback* pImpl = Impl();
        if (pImpl)
        {
            pImpl->Destroy(0);
            if (IsRemote())
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                FreeFn14005EF70 pfnFree = (*reinterpret_cast<AllocatorVtbl14005EF70**>(pAllocator))->pfnFree;
                pfnFree(pAllocator, Impl());
            }
        }
    }
    bool IsRemote() const { return (*reinterpret_cast<const unsigned char*>(&nTagged) & 1) != 0; }
    IGameCallback* Impl()
    {
        return IsRemote() ? reinterpret_cast<IGameCallback*>(nTagged & ~1ull) : reinterpret_cast<IGameCallback*>(this);
    }
};
void sub_00000001403221C0(unsigned char* pMessage, int nSize, bool bQueued, GameCallback& fnWait);   // 0x00000001403221C0

inline bool GAME_HasClient(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (pClient->nClientId == nClientId)
            return true;
    }
    return false;
}

inline D2ClientStrc* CLIENTS_FindInTable(unsigned int nKey)
{
    int nClientId = nKey;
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

inline bool CLIENTS_GetQueued(D2ClientStrc* pClient, unsigned char** ppMessage, int* pSize)
{
    if (!pClient)
        return false;
    if (pClient->nQueuedSize < 1)
        return false;
    if (pClient->nQueuedWait < 1)
        return false;
    *ppMessage = pClient->aQueued;
    *pSize = pClient->nQueuedSize;
    return true;
}

// 0x0000000140322000
void sub_0000000140322000(GrowArray_1400D6190** ppWaiting, int nClientId)
{
    D2GameStrc* pGame = GAME_GetFromClientId(nClientId);
    if (!pGame)
    {
        sub_0000000140322420(*ppWaiting, nClientId);
        return;
    }
    D2ClientStrc* pClient = CLIENTS_GetFromId(pGame, nClientId);
    if (!pClient)
    {
        sub_0000000140322420(*ppWaiting, nClientId);
        return;
    }
    if (pGame->frame == pClient->nQueuedFrame)
        return;
    unsigned char* pMessage;
    int nSize;
    if (!CLIENTS_GetQueued(pClient, &pMessage, &nSize))
    {
        sub_0000000140322420(*ppWaiting, nClientId);
        return;
    }
    sub_0000000140322420(*ppWaiting, nClientId);
    GameCallback fnWait(WaitAgain_140322000{ nClientId, *ppWaiting });
    sub_00000001403221C0(pMessage, nSize - 4, true, fnWait);
}
