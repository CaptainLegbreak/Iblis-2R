#include <new>
#include <string.h>
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Target_1412E5940
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E5940
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1412E5940()
    {
        Target_1412E5940* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412E5940*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412E5940*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

struct Text_1412E5940
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1412E5940() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Bits_1412E5940
{
    unsigned int aHasBits[1];               // 0x00
    int nCachedSize;                        // 0x04

    // non-original: the message's vtable is set here, because the original stores it after the members.
    Bits_1412E5940(const void** ppVtbl)
    {
        nCachedSize = 0; if (*ppVtbl != this) aHasBits[0] = 0;
        *ppVtbl = g_000000014170DFC0;
    }
};
struct Request_1412E5940
{
    const void* pVtbl;                      // 0x00
    Text_1412E5940 t;                       // 0x08
    Bits_1412E5940 tBits = Bits_1412E5940(&pVtbl);   // 0x30

    ~Request_1412E5940();
};
struct Object_14132F0A0;
void sub_000000014132F0A0(Object_14132F0A0* pObject);   // 0x000000014132F0A0
inline Request_1412E5940::~Request_1412E5940() { sub_000000014132F0A0(reinterpret_cast<Object_14132F0A0*>(this)); }

struct Lock_1412E5940
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
// A callable slot: inline, its vtable first, or on the heap behind a pointer whose lowest bit is set; 1 alone is empty.
struct Payload_1412F4B00
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08
};
struct EmptyPayload_141326950 : Payload_1412F4B00
{
    __forceinline EmptyPayload_141326950() : Payload_1412F4B00() { nValue = 1; }
};

// Blizzard's string, empty in its inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct Object_141326F00;
struct ITarget_141326950
{
    virtual void Slot0();
    virtual void Send(Object_141326F00* pRequest);
};
struct Object_1413250D0;

struct Shared_141326950
{
    void* pObject;
    void* pShared;
    __forceinline Shared_141326950() : pObject(nullptr), pShared(nullptr) {}
};

// A request: its number, its type's id and its callbacks.
struct Request_141326950
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptyPayload_141326950 tCallback18;     // 0x18
    EmptyPayload_141326950 tCallback40;     // 0x40
    String_1400357E0 tString68;             // 0x68
    String_1400357E0 tString90;             // 0x90
    EmptyPayload_141326950 tCallbackB8;     // 0xB8
    Shared_141326950 tOwner;                // 0xE0

    __forceinline Request_141326950(int n, void* p) : nState(0), nId(n), nTypeId(0xBB6DCAA4), pTarget(p) {}
};

void sub_0000000141353FB0(Object_141326F00* pThis, Payload_1412F4B00& tHandler);   // 0x0000000141353FB0
void sub_00000001413250D0(Object_1413250D0* pThis);   // 0x00000001413250D0

struct Service_1412E5940;
extern void* g_00000001417126E8[];   // 0x00000001417126E8
struct OnSites
{
    Service_1412E5940* pService;            // 0x00
};
struct Callback2_1412E5940 : Callback_1412E5940
{
    Callback2_1412E5940(const OnSites& t) { aWords[0] = (unsigned long long)g_00000001417126E8; aWords[1] = (unsigned long long)t.pService; }
};
struct Client_1412E5940
{
    int nId;                                // 0x00
    ITarget_141326950* pChannel;            // 0x08
    void* p10;                              // 0x10
    Lock_1412E5940* pLock;                  // 0x18

    __forceinline void GetSitePingList(const void* pRequest, OnSites t);
};
struct Guard_1412E5940
{
    Lock_1412E5940* p;

    Guard_1412E5940(Lock_1412E5940* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412E5940() { p->Leave(); }
};
__forceinline void Client_1412E5940::GetSitePingList(const void* pTarget, OnSites t)
{
    Guard_1412E5940 tGuard(pLock);
    Callback2_1412E5940 tHandler(t);
    Request_141326950 tRequest(nId, const_cast<void*>(pTarget));
    sub_0000000141353FB0((Object_141326F00*)&tRequest, reinterpret_cast<Payload_1412F4B00&>(tHandler));
    pChannel->Send((Object_141326F00*)&tRequest);
    sub_00000001413250D0((Object_1413250D0*)&tRequest);
}
struct ITransport
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual bool IsReady();
};
struct Service_1412E5940
{
    void* pVtbl;                            // 0x000
    void* p08;                              // 0x008
    ITransport* pTransport;                 // 0x010
    char a018[0x30 - 0x18];
    Client_1412E5940* pClient;              // 0x030
    char a038[0x1D0 - 0x38];
    void* pPending;                         // 0x1D0
};
__forceinline void AskIt(Service_1412E5940* const pService)
{
    Request_1412E5940 tMessage = Request_1412E5940();
    pService->pClient->GetSitePingList(&tMessage, OnSites{pService});
}
struct AskForSites
{
    Service_1412E5940* pService;            // 0x00

    void operator()() const;
};

// Asks the server for the sites to ping, when it is there.
// 0x00000001412E5940
void AskForSites::operator()() const
{
    if (!pService->pTransport->IsReady())
    {
        pService->pPending = nullptr;
        return;
    }
    Request_1412E5940 tMessage = Request_1412E5940();
    pService->pClient->GetSitePingList(&tMessage, OnSites{pService});

}
