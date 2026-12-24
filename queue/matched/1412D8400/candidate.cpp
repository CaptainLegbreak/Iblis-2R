#include <string.h>
#include <new>
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Target_1412D8400
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412D8400
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1412D8400()
    {
        Target_1412D8400* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412D8400*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412D8400*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

struct Text_1412D8400
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1412D8400() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
// The message's has-bits and cached size.
struct Bits_1412D8400
{
    unsigned int aHasBits[1];               // 0x00
    int nCachedSize;                        // 0x04

    // non-original: the message's vtable is set here, because the original stores it after the members.
    Bits_1412D8400(const void** ppVtbl)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        *ppVtbl = g_000000014170DFC0;
    }
};
// An empty generated message.
struct Request_1412D8400
{
    const void* pVtbl;                      // 0x00
    Text_1412D8400 t;                       // 0x08
    Bits_1412D8400 tBits = Bits_1412D8400(&pVtbl);   // 0x30

    ~Request_1412D8400();
};
struct Object_14132F0A0;
void sub_000000014132F0A0(Object_14132F0A0* pObject);   // 0x000000014132F0A0
inline Request_1412D8400::~Request_1412D8400() { sub_000000014132F0A0(reinterpret_cast<Object_14132F0A0*>(this)); }

struct Payload_1412F4B00;
struct Client_141326950
{
    void sub_000000014136D550(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014136D550

    char unk0x00[0x40];
};
struct Lock_1412D8400
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Reply_1412D8400
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Send(void* pContext, int nError, void* pData);
};
struct Service_1412D8400
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual bool IsReady();

    Client_141326950 tClient;               // 0x08
    Reply_1412D8400 tReply;                 // 0x48

    Lock_1412D8400* GetLock() { return *reinterpret_cast<Lock_1412D8400**>(reinterpret_cast<char*>(this) + 0x20); }
};
struct Bound_1412D8400
{
    Service_1412D8400* pService;            // 0x00
    void* pContext;                         // 0x08
};
struct Fn_1412D8400
{
    Bound_1412D8400 t;
};
struct ImplBase_1412D8400
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412D8400 : ImplBase_1412D8400, Fn_1412D8400
{
    Impl_1412D8400(const Fn_1412D8400& t) : Fn_1412D8400(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412D8400 : Callback_1412D8400
{
    Callback2_1412D8400(const Fn_1412D8400& t) { new (aWords) Impl_1412D8400(t); }
};
struct Guard_1412D8400
{
    Lock_1412D8400* p;

    Guard_1412D8400(Lock_1412D8400* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412D8400() { p->Leave(); }
};

// Sends an empty request whose answer goes to the service with pContext, or says that the service isn't ready.
// 0x00000001412D8400
void sub_00000001412D8400(Service_1412D8400* pService, void* pContext)
{
    Guard_1412D8400 tGuard(pService->GetLock());
    if (!pService->IsReady())
    {
        pService->tReply.Send(pContext, 0xC, nullptr);
        return;
    }
    alignas(16) Fn_1412D8400 tBound = {{pService, pContext}};
    Callback2_1412D8400 tCallback(tBound);
    Request_1412D8400 tRequest = Request_1412D8400();
    pService->tClient.sub_000000014136D550(&tRequest, reinterpret_cast<Payload_1412F4B00&>(tCallback));
}
