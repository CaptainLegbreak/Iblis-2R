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
struct Target_1412E1570
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E1570
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412E1570* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E1570*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412E1570*>(this);
    }
    ~Callback_1412E1570()
    {
        if (Target_1412E1570* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E1570
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nRequest;            // 0x08
};
// The captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412E1570 : Impl_1412E1570
{
    Capture_1412E1570(LobbyV1Impl* p, unsigned long long n) { pLobby = p; nRequest = n; }
};
struct ImplBase_1412E1570
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Call();   // 0x00000001412E3D20
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E3D00
};
struct Functor_1412E1570 : ImplBase_1412E1570, Impl_1412E1570
{
    Functor_1412E1570(const Impl_1412E1570& t) : Impl_1412E1570(t) {}
};
struct Handler_1412E1570 : Callback_1412E1570
{
    Handler_1412E1570(const Impl_1412E1570& t) { ::new ((void*)aWords) Functor_1412E1570(t); }
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern const char g_0000000141711E98[];   // 0x0000000141711E98
struct GenericRequest_1412E1570
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nLobbyId;            // 0x38

    GenericRequest_1412E1570()
    {
        nCachedSize = 0;
        nLobbyId = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pVtbl = g_0000000141711E98;
    }
    ~GenericRequest_1412E1570();   // 0x000000014137A430
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
};

struct ILock_1412E1570
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E1570
{
    ILock_1412E1570* pLock;

    Guard_1412E1570(ILock_1412E1570* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E1570() { pLock->Unlock(); }
};
struct Node_1412E1570;
struct Iterator_1412E1570
{
    Node_1412E1570* pNode;                  // 0x00
    Node_1412E1570** ppBucket;              // 0x08
    Node_1412E1570** ppEnd;                 // 0x10
};
struct Map_1412E1570
{
    unsigned long long aUnknown[5];

    Iterator_1412E1570 find(unsigned long long nKey);   // 0x00000001412E2A20
    bool Contains(unsigned long long nKey)
    {
        const Iterator_1412E1570 tFound = find(nKey);
        return tFound.pNode != nullptr;
    }
};
struct Client_1412E1570
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void LeaveLobby(GenericRequest_1412E1570* pRequest, Callback_1412E1570& tHandler);   // 0x0000000141372970
};
struct Listener_1412E1570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void OnLeft(unsigned long long nRequest);
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E1570 tClient;               // 0x08
    ILock_1412E1570* pLock;                 // 0x28
    Listener_1412E1570 tListener;           // 0x30
    char unk0x38[0x38];
    bool bConnected;                        // 0x70
    Map_1412E1570 tLobbies;                 // 0x78

    void LeaveLobby(unsigned long long nLobbyId);
};

// 0x00000001412E1570
void LobbyV1Impl::LeaveLobby(unsigned long long nLobbyId)
{
    Guard_1412E1570 tGuard(pLock);
    if (!bConnected)
        return;
    if (!tLobbies.Contains(nLobbyId))
    {
        tListener.OnLeft(nLobbyId);
        return;
    }
    GenericRequest_1412E1570 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tClient.LeaveLobby(&tRequest, Handler_1412E1570(Capture_1412E1570(this, nLobbyId)));
}
