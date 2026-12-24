#include <string.h>
#include <new>
struct Lock_141370270
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370270
{
    Lock_141370270* p;

    Guard_141370270(Lock_141370270* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370270() { p->Leave(); }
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
    void sub_0000000141401780(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401780

    char unk0x00[0x28];
};

struct Target_141370270
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370270
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370270()
    {
        Target_141370270* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370270*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370270*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Iterator_141371730
{
    struct Node_141370270* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Missing(unsigned long long nKey);
};
struct Service_141370270
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370270 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370270* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370270* GetLock() { return *reinterpret_cast<Lock_141370270**>(reinterpret_cast<char*>(this) + 0x28); }
};
struct Text_141370270
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141370270() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
extern const char g_00000001417FF078[];   // 0x00000001417FF078
struct Request_141370270
{
    const void* pVtbl;                      // 0x00
    Text_141370270 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38

    Request_141370270() { memset(aHasBits, 0, sizeof(aHasBits)); nCachedSize = 0; pVtbl = g_00000001417FF078; }
    ~Request_141370270();
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
};
struct sub_0000000141409250Obj;
void sub_0000000141409250(sub_0000000141409250Obj* p);   // 0x0000000141409250
inline Request_141370270::~Request_141370270() { sub_0000000141409250(reinterpret_cast<sub_0000000141409250Obj*>(this)); }

struct Bound_141370270
{
    Service_141370270* pService;           // 0x00
    unsigned long long nKey;                // 0x08
};
struct Fn_141370270
{
    Bound_141370270 t;
};
struct ImplBase_141370270
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
struct Impl_141370270 : ImplBase_141370270, Fn_141370270
{
    Impl_141370270(Fn_141370270 b) : Fn_141370270(b) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141370270 : Callback_141370270
{
    Callback2_141370270(Fn_141370270 t) { new (aWords) Impl_141370270(t); }
};

// Asks the server about a key that the table has, or says that it has none.
// 0x0000000141370270
void sub_0000000141370270(Service_141370270* pService, unsigned long long nKey)
{
    Guard_141370270 tGuard(pService->GetLock());
    if (!pService->bReady)
        return;
    Node_141370270* pNode = pService->Find(nKey);
    if (!pNode)
    {
        pService->tListener.Missing(nKey);
        return;
    }
    Request_141370270 tRequest;
    tRequest.SetKey(nKey);
    alignas(16) Fn_141370270 tBound = {{pService, nKey}};
    pService->tClient.sub_0000000141401780(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370270&&>(Callback2_141370270(tBound))));
}
