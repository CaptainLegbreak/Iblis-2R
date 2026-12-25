// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
struct Target_1412E16C0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E16C0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E16C0* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E16C0*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E16C0*>(this);
    }
    ~Callback_1412E16C0()
    {
        if (Target_1412E16C0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern const char g_0000000141711E98[];   // 0x0000000141711E98
// the derived message's own vtable: the linker folded it with the generic request's
extern const char g_DisbandVtbl[];   // 0x0000000141711E98
struct Message_000000014137A520
{
    void MergeFrom(const Message_000000014137A520& from);   // 0x000000014137A520
};
struct GenericRequest_1412E16C0
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nLobbyId;            // 0x38

    GenericRequest_1412E16C0() : pVtbl(g_0000000141711E98)
    {
        nCachedSize = 0;
        nLobbyId = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    GenericRequest_1412E16C0(const GenericRequest_1412E16C0& tFrom) : pVtbl(g_0000000141711E98)
    {
        nCachedSize = 0;
        nLobbyId = 0;
        memset(aHasBits, 0, sizeof(aHasBits));

        reinterpret_cast<Message_000000014137A520*>(this)->MergeFrom(reinterpret_cast<const Message_000000014137A520&>(tFrom));
    }
    ~GenericRequest_1412E16C0();   // 0x000000014137A430
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
};
// Its own message type; the image folded its vtable with the generic one's.
struct DisbandRequest_1412E16C0 : GenericRequest_1412E16C0
{
    DisbandRequest_1412E16C0() { pVtbl = g_DisbandVtbl; }
    DisbandRequest_1412E16C0(const DisbandRequest_1412E16C0& tFrom) : GenericRequest_1412E16C0(tFrom) { pVtbl = g_DisbandVtbl; }
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141712100[];   // 0x0000000141712100
struct Impl_1412E16C0
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nLobbyId;            // 0x08
    DisbandRequest_1412E16C0 tRequest;      // 0x10

    Impl_1412E16C0(LobbyV1Impl* p, unsigned long long n, const DisbandRequest_1412E16C0& t) : pLobby(p), nLobbyId(n), tRequest(t) {}
};
struct ImplBase_1412E16C0
{
    void* const* pVtbl;                     // 0x00

    ImplBase_1412E16C0() : pVtbl(g_000000014162B7F8) {}
};
struct Functor_1412E16C0 : ImplBase_1412E16C0
{
    Impl_1412E16C0 tImpl;                   // 0x08

    Functor_1412E16C0(const Impl_1412E16C0& t) : tImpl(t) { pVtbl = g_0000000141712100; }
};
struct Handler_1412E16C0 : Callback_1412E16C0
{
    Handler_1412E16C0(Impl_1412E16C0 t)
    {
        nTagged = 1;
        void* const p = sub_0000000140B3AC60()->Allocate(sizeof(Functor_1412E16C0), 0x10);
        if (p != this)
            nTagged = reinterpret_cast<unsigned long long>(p) | 1;
        ::new (p) Functor_1412E16C0(t);
    }
};
struct ILock_1412E16C0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E16C0
{
    ILock_1412E16C0* pLock;

    Guard_1412E16C0(ILock_1412E16C0* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E16C0() { pLock->Unlock(); }
};
struct Lobby_1412E16C0
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E16C0
{
    Node_1412E16C0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E16C0* pLobby;                // 0x10
};
struct Iterator_1412E16C0
{
    Node_1412E16C0* pNode;                  // 0x00
    Node_1412E16C0** ppBucket;              // 0x08
    Node_1412E16C0** ppEnd;                 // 0x10
};
struct Map_1412E16C0
{
    unsigned long long aUnknown[5];

    Iterator_1412E16C0 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E16C0* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E16C0 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E16C0
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void DisbandLobby(DisbandRequest_1412E16C0* pRequest, const Callback_1412E16C0& tHandler);   // 0x0000000141372860
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E16C0 tClient;               // 0x08
    ILock_1412E16C0* pLock;                 // 0x28
    char unk0x30[0x40];
    bool bConnected;                        // 0x70
    Map_1412E16C0 tLobbies;                 // 0x78

    void DisbandLobby(unsigned long long nLobbyId);
};

// 0x00000001412E16C0
void LobbyV1Impl::DisbandLobby(unsigned long long nLobbyId)
{
    Guard_1412E16C0 tGuard(pLock);
    if (!bConnected)
        return;
    Node_1412E16C0* const pNode = tLobbies.Lookup(nLobbyId);
    if (!pNode || !pNode->pLobby->bOwner)
        return;
    DisbandRequest_1412E16C0 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tClient.DisbandLobby(&tRequest, Handler_1412E16C0(Impl_1412E16C0(this, nLobbyId, tRequest)));
}
