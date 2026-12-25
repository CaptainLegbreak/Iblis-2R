// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Blizzard's string with its 16-byte inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        *pData = 0;
    }
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E1900
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E1900
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E1900* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E1900*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E1900*>(this);
    }
    ~Callback_1412E1900()
    {
        if (Target_1412E1900* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct ImplBase_1412E1900
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Call();   // 0x0000000140063C80
    virtual void* MoveTo(void* pTo);   // 0x0000000140066BF0
    virtual void* CopyTo(void* pTo);   // 0x000000014008A190
};
// The answer isn't looked at: a functor without members.
struct Handler_1412E1900 : Callback_1412E1900
{
    Handler_1412E1900() { ::new ((void*)&nTagged) ImplBase_1412E1900; }
};

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_000000014171EE30[];   // 0x000000014171EE30
struct MessageLite_1412E1900
{
    const void* pVtbl;                      // 0x00

    ~MessageLite_1412E1900() { pVtbl = g_000000014167F0C8; }
};
struct KickFromLobbyRequest_1412E1900 : MessageLite_1412E1900
{
    String_1400357E0 tUnknownFields;        // 0x08
    union
    {
        unsigned long long nBitsAndSize;    // 0x30  cleared in one go
        struct
        {
            unsigned int aHasBits[1];       // 0x30
            int nCachedSize;                // 0x34
        };
    };
    unsigned long long nLobbyId;            // 0x38
    unsigned long long nUserId;             // 0x40

    KickFromLobbyRequest_1412E1900()
    {
        nBitsAndSize = 0;
        nLobbyId = 0;
        nUserId = 0;
        pVtbl = g_000000014171EE30;
    }
    ~KickFromLobbyRequest_1412E1900() { pVtbl = g_000000014171EE30; }
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
    void set_user_id(unsigned long long n)
    {
        aHasBits[0] |= 2;
        nUserId = n;
    }
};

struct ILock_1412E1900
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E1900
{
    ILock_1412E1900* pLock;

    Guard_1412E1900(ILock_1412E1900* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E1900() { pLock->Unlock(); }
};
struct Lobby_1412E1900
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E1900
{
    Node_1412E1900* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E1900* pLobby;                // 0x10
};
struct Iterator_1412E1900
{
    Node_1412E1900* pNode;                  // 0x00
    Node_1412E1900** ppBucket;              // 0x08
    Node_1412E1900** ppEnd;                 // 0x10
};
struct Map_1412E1900
{
    unsigned long long aUnknown[5];

    Iterator_1412E1900 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E1900* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E1900 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E1900
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void KickFromLobby(KickFromLobbyRequest_1412E1900* pRequest, Callback_1412E1900& tHandler);   // 0x0000000141372A80
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E1900 tClient;               // 0x08
    ILock_1412E1900* pLock;                 // 0x28
    char unk0x30[0x40];
    bool bConnected;                        // 0x70
    Map_1412E1900 tLobbies;                 // 0x78

    void KickFromLobby(unsigned long long nLobbyId, unsigned long long nUserId);
};

// 0x00000001412E1900
void LobbyV1Impl::KickFromLobby(unsigned long long nLobbyId, unsigned long long nUserId)
{
    Guard_1412E1900 tGuard(pLock);
    if (!bConnected)
        return;
    Node_1412E1900* const pNode = tLobbies.Lookup(nLobbyId);
    if (!pNode)
        return;
    Lobby_1412E1900* const pLobby = pNode->pLobby;
    if (!pLobby->bOwner)
        return;

    KickFromLobbyRequest_1412E1900 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tRequest.set_user_id(nUserId);
    tClient.KickFromLobby(&tRequest, Handler_1412E1900());
}
