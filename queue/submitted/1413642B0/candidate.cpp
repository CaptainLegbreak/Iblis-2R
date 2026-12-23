#include <string.h>
#include <new>
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Target_1413642B0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1413642B0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1413642B0()
    {
        Target_1413642B0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413642B0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413642B0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_00000001417FB418[];   // 0x00000001417FB418

struct Text_1413642B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1413642B0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
// The message's has-bits and cached size.
struct Bits_1413642B0
{
    unsigned int aHasBits[1];               // 0x00
    int nCachedSize;                        // 0x04

    // non-original: the message's vtable is set here, because the original stores it after the members.
    Bits_1413642B0(const void** ppVtbl)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        *ppVtbl = g_00000001417FB418;
    }
};
// An empty generated message.
struct Request_1413642B0
{
    const void* pVtbl;                      // 0x00
    Text_1413642B0 t;                       // 0x08
    Bits_1413642B0 tBits = Bits_1413642B0(&pVtbl);   // 0x30

    ~Request_1413642B0();
};
struct Object_1413BD430;
void sub_00000001413BD430(Object_1413BD430* pObject);   // 0x00000001413BD430
inline Request_1413642B0::~Request_1413642B0() { sub_00000001413BD430(reinterpret_cast<Object_1413BD430*>(this)); }

struct Payload_1413832F0;
struct Client_1413B4CD0
{
    void sub_00000001413FC350(void* pTarget, Payload_1413832F0& tHandler);   // 0x00000001413FC350

    char unk0x00[0x40];
};
struct Lock_1413642B0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Reply_1413642B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Send(void* pContext, int nError, void* pData);
};
struct Service_1413642B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual bool IsReady();

    Client_1413B4CD0 tClient;               // 0x08
    Reply_1413642B0 tReply;                 // 0x48

    Lock_1413642B0* GetLock() { return *reinterpret_cast<Lock_1413642B0**>(reinterpret_cast<char*>(this) + 0x20); }
};
struct Bound_1413642B0
{
    Service_1413642B0* pService;            // 0x00
    void* pContext;                         // 0x08
};
struct Fn_1413642B0
{
    Bound_1413642B0 t;
};
struct ImplBase_1413642B0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_1413642B0 : ImplBase_1413642B0, Fn_1413642B0
{
    Impl_1413642B0(const Fn_1413642B0& t) : Fn_1413642B0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_1413642B0 : Callback_1413642B0
{
    Callback2_1413642B0(const Fn_1413642B0& t) { new (aWords) Impl_1413642B0(t); }
};
struct Guard_1413642B0
{
    Lock_1413642B0* p;

    Guard_1413642B0(Lock_1413642B0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413642B0() { p->Leave(); }
};

// Sends an empty request whose answer goes to the service with pContext, or says that the service isn't ready.
// 0x00000001413642B0
void sub_00000001413642B0(Service_1413642B0* pService, void* pContext)
{
    Guard_1413642B0 tGuard(pService->GetLock());
    if (!pService->IsReady())
    {
        pService->tReply.Send(pContext, 0xC, nullptr);
        return;
    }
    alignas(16) Fn_1413642B0 tBound = {{pService, pContext}};
    Callback2_1413642B0 tCallback(tBound);
    Request_1413642B0 tRequest = Request_1413642B0();
    pService->tClient.sub_00000001413FC350(&tRequest, reinterpret_cast<Payload_1413832F0&>(tCallback));
}
