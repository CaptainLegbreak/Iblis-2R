#include <new>
struct Lock_141370910
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370910
{
    Lock_141370910* p;

    Guard_141370910(Lock_141370910* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370910() { p->Leave(); }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Payload_1413832F0;
struct Client_1413B4CD0
{
    void sub_0000000141401AB0(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401AB0

    char unk0x00[0x28];
};

struct Target_141370910
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370910
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370910()
    {
        Target_141370910* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370910*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370910*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Group_141370910
{
    char unk0x00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_141370910
{
    Node_141370910* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_141370910* pGroup;               // 0x10
};
struct Iterator_141371730
{
    struct Node_141370910* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370910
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
    virtual void Failed(unsigned long long nContext, unsigned long long nError, const char* pText);
};
struct Service_141370910
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370910 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370910* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370910* GetLock() { return *reinterpret_cast<Lock_141370910**>(reinterpret_cast<char*>(this) + 0x28); }
};
extern const char g_00000001417FF3B0[];   // 0x00000001417FF3B0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Object_14140A7E0
{
    const void* pVtbl;                      // 0x00
    char tName[0x28];                       // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    int nValue;                             // 0x50

    Object_14140A7E0();   // 0x000000014140A7E0
};
struct IProvider;
void sub_000000014140A850(IProvider* pThis);   // 0x000000014140A850
struct Request_141370910 : Object_14140A7E0
{
    Request_141370910() { pVtbl = g_00000001417FF3B0; }
    ~Request_141370910() { sub_000000014140A850(reinterpret_cast<IProvider*>(this)); }
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    void SetValue(int n) { aHasBits[0] |= 2; nValue = n; }
};
struct Bound_141370910
{
    Service_141370910* pService;           // 0x00
    unsigned long long nContext;            // 0x08
};
struct Fn_141370910
{
    Bound_141370910 t;
};
struct ImplBase_141370910
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
struct Impl_141370910 : ImplBase_141370910, Fn_141370910
{
    Impl_141370910(Fn_141370910 b) : Fn_141370910(b) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141370910 : Callback_141370910
{
    Callback2_141370910(Fn_141370910 t) { new (aWords) Impl_141370910(t); }
};

// Asks for a value of an open group, or says why it can't.
// 0x0000000141370910
void sub_0000000141370910(Service_141370910* pService, unsigned long long nContext, unsigned long long nKey, int nValue)
{
    Guard_141370910 tGuard(pService->GetLock());
    if (!pService->bReady)
    {
        pService->tListener.Failed(nContext, 0x50000000Cull, g_00000001415F6C40);
        return;
    }
    Node_141370910* pNode = pService->Find(nKey);
    if (!pNode)
    {
        pService->tListener.Failed(nContext, 0x500000007ull, g_00000001415F6C40);
        return;
    }
    if (!pNode->pGroup->bOpen)
    {
        pService->tListener.Failed(nContext, 0x500000019ull, g_00000001415F6C40);
        return;
    }
    Request_141370910 tRequest;
    tRequest.SetKey(nKey);
    tRequest.SetValue(nValue);
    alignas(16) Fn_141370910 tBound = {{pService, nContext}};
    pService->tClient.sub_0000000141401AB0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370910&&>(Callback2_141370910(tBound))));
}
