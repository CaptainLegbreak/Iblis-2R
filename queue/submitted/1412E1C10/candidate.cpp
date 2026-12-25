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

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E1C10
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E1C10
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E1C10* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E1C10*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E1C10*>(this);
    }
    ~Callback_1412E1C10()
    {
        if (Target_1412E1C10* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E1C10
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nRequest;            // 0x08
};
// The captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412E1C10 : Impl_1412E1C10
{
    Capture_1412E1C10(LobbyV1Impl* p, unsigned long long n) { pLobby = p; nRequest = n; }
};
struct ImplBase_1412E1C10
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Visit();   // 0x00000001412E3B50
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E3B30
};
struct Functor_1412E1C10 : ImplBase_1412E1C10, Impl_1412E1C10
{
    Functor_1412E1C10(const Impl_1412E1C10& t) : Impl_1412E1C10(t) {}
};
struct Handler_1412E1C10 : Callback_1412E1C10
{
    Handler_1412E1C10(const Impl_1412E1C10& t) { ::new ((void*)&nTagged) Functor_1412E1C10(t); }
};

extern const char g_00000001417120A0[];   // 0x00000001417120A0
struct Object_14137B9C0
{
    const void* pVtbl;                      // 0x00
    char tUnknownFields[0x28];              // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nLobbyId;            // 0x38
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    int nUserId;                            // 0x50

    Object_14137B9C0();   // 0x000000014137B9C0
};
struct InviteRequest_1412E1C10 : Object_14137B9C0
{
    InviteRequest_1412E1C10() { pVtbl = g_00000001417120A0; }
    ~InviteRequest_1412E1C10();   // 0x000000014137BA30
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
    void set_user_id(int n)
    {
        aHasBits[0] |= 2;
        nUserId = n;
    }
};

struct ILock_1412E1C10
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E1C10
{
    ILock_1412E1C10* pLock;

    Guard_1412E1C10(ILock_1412E1C10* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E1C10() { pLock->Unlock(); }
};
struct Lobby_1412E1C10
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E1C10
{
    Node_1412E1C10* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E1C10* pLobby;                // 0x10
};
struct Iterator_1412E1C10
{
    Node_1412E1C10* pNode;                  // 0x00
    Node_1412E1C10** ppBucket;              // 0x08
    Node_1412E1C10** ppEnd;                 // 0x10
};
struct Map_1412E1C10
{
    unsigned long long aUnknown[5];

    Iterator_1412E1C10 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E1C10* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E1C10 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E1C10
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void InviteToLobby(InviteRequest_1412E1C10* pRequest, Callback_1412E1C10& tHandler);   // 0x0000000141372CA0
};
struct Listener_1412E1C10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnError(unsigned long long nRequest, unsigned long long nError, const char* szText);
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E1C10 tClient;               // 0x08
    ILock_1412E1C10* pLock;                 // 0x28
    Listener_1412E1C10 tListener;           // 0x30
    char unk0x38[0x38];
    bool bConnected;                        // 0x70
    Map_1412E1C10 tLobbies;                 // 0x78

    void InviteToLobbyByAuroraId(unsigned long long nRequest, unsigned long long nLobbyId, int nAuroraId);
};

// 0x00000001412E1C10
void LobbyV1Impl::InviteToLobbyByAuroraId(unsigned long long nRequest, unsigned long long nLobbyId, int nAuroraId)
{
    Guard_1412E1C10 tGuard(pLock);
    if (!bConnected)
    {
        tListener.OnError(nRequest, 0x50000000Cull, "[INTERNAL] Not Connected");
        return;
    }
    Node_1412E1C10* const pNode = tLobbies.Lookup(nLobbyId);
    if (!pNode)
    {
        tListener.OnError(nRequest, 0x500000007ull, "[INTERNAL] Invalid Id");
        return;
    }
    if (!pNode->pLobby->bOwner)
    {
        tListener.OnError(nRequest, 0x500000019ull, "[INTERNAL] Not Owner");
        return;
    }
    InviteRequest_1412E1C10 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tRequest.set_user_id(nAuroraId);
    tClient.InviteToLobby(&tRequest, Handler_1412E1C10(Capture_1412E1C10(this, nRequest)));
}
