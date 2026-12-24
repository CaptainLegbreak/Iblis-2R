#include <new>
#include <string.h>
struct Lock_141370CC0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370CC0
{
    Lock_141370CC0* p;

    Guard_141370CC0(Lock_141370CC0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370CC0() { p->Leave(); }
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

struct Target_141370CC0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370CC0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370CC0()
    {
        Target_141370CC0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370CC0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370CC0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Group_141370CC0
{
    char unk0x00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_141370CC0
{
    Node_141370CC0* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_141370CC0* pGroup;               // 0x10
};
struct Iterator_141371730
{
    struct Node_141370CC0* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370CC0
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
struct Service_141370CC0
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370CC0 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370CC0* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370CC0* GetLock() { return *reinterpret_cast<Lock_141370CC0**>(reinterpret_cast<char*>(this) + 0x28); }
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const char* pText) { return assign(pText, *pText ? strlen(pText) : 0); }
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417FF3B0[];   // 0x00000001417FF3B0
struct Object_14140A7E0
{
    const void* pVtbl;                      // 0x00
    char tName[0x28];                       // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    ProtoString_1413B9650* pName;           // 0x40
    void* pUnk48;                           // 0x48
    int nValue;                             // 0x50

    Object_14140A7E0();   // 0x000000014140A7E0
};
// A member as the server describes it.
struct Member_141370CC0
{
    const void* pVtbl;                      // 0x00
    char tName08[0x28];                     // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pName;           // 0x38
    unsigned long long nRole;               // 0x40

    void SetName(const char* pText)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141DEAF58)
            pName = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        *reinterpret_cast<String_140035890*>(pName) = pText;
    }
    void SetRole(unsigned long long n) { aHasBits[0] |= 2; nRole = n; }
};
struct IProvider;
void sub_000000014140A850(IProvider* pThis);   // 0x000000014140A850
struct Request_141370CC0 : Object_14140A7E0
{
    Request_141370CC0() { pVtbl = g_00000001417FF3B0; }
    ~Request_141370CC0() { sub_000000014140A850(reinterpret_cast<IProvider*>(this)); }
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    Member_141370CC0* MutableMember();   // 0x000000014136E110
};
struct Bound_141370CC0
{
    Service_141370CC0* pService;           // 0x00
    unsigned long long nContext;            // 0x08
};
struct ImplBase_141370CC0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_141370CC0 : ImplBase_141370CC0, Bound_141370CC0
{
    Impl_141370CC0(const Bound_141370CC0& t) : Bound_141370CC0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141370CC0 : Callback_141370CC0
{
    Callback2_141370CC0(const Bound_141370CC0& t) { new (aWords) Impl_141370CC0(t); }
};

// Asks to change a member of an open group, or says why it can't.
// 0x0000000141370CC0
void sub_0000000141370CC0(Service_141370CC0* pService, unsigned long long nContext, unsigned long long nKey, const char* pText, unsigned long long nRole)
{
    Guard_141370CC0 tGuard(pService->GetLock());
    if (!pService->bReady)
    {
        pService->tListener.Failed(nContext, 0x50000000Cull, g_00000001415F6C40);
        return;
    }
    Node_141370CC0* pNode = pService->Find(nKey);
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
    Request_141370CC0 tRequest;
    tRequest.SetKey(nKey);
    tRequest.MutableMember()->SetName(pText);
    tRequest.MutableMember()->SetRole(nRole);
    alignas(16) Bound_141370CC0 tBound = {pService, nContext};
    Client_1413B4CD0& tClient = pService->tClient;
    tClient.sub_0000000141401AB0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370CC0&&>(Callback2_141370CC0(tBound))));
}
