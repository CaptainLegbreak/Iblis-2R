// iblis: std:c++17
#include <string.h>
#include <new>
struct Lock_1413703C0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1413703C0
{
    Lock_1413703C0* p;

    Guard_1413703C0(Lock_1413703C0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413703C0() { p->Leave(); }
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
    void sub_0000000141401670(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401670

    char unk0x00[0x28];
};

struct Target_1413703C0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1413703C0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1413703C0()
    {
        Target_1413703C0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413703C0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413703C0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Iterator_141371730
{
    struct Node_1413703C0* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Group_1413703C0
{
    char a00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_1413703C0
{
    Node_1413703C0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Group_1413703C0* pGroup;                // 0x10
};
struct Listener_1413703C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Missing(unsigned long long nKey);
};
struct Service_1413703C0
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_1413703C0 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_1413703C0* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_1413703C0* GetLock() { return *reinterpret_cast<Lock_1413703C0**>(reinterpret_cast<char*>(this) + 0x28); }
};
struct Text_1413703C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1413703C0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
extern const char g_00000001417FF078[];   // 0x00000001417FF078
extern const char g_00000001417FF078_Base[];   // 0x00000001417FF078
struct Message_0000000141409340
{
    void MergeFrom(const Message_0000000141409340& from);   // 0x0000000141409340
};
struct Request_1413703C0
{
    const void* pVtbl;                      // 0x00
    Text_1413703C0 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38

    Request_1413703C0() { memset(aHasBits, 0, sizeof(aHasBits)); nCachedSize = 0; pVtbl = g_00000001417FF078; }
    Request_1413703C0(const Request_1413703C0& t);
    ~Request_1413703C0();
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
};
struct sub_0000000141409250Obj;
void sub_0000000141409250(sub_0000000141409250Obj* p);   // 0x0000000141409250
inline Request_1413703C0::~Request_1413703C0() { sub_0000000141409250(reinterpret_cast<sub_0000000141409250Obj*>(this)); }

inline Request_1413703C0::Request_1413703C0(const Request_1413703C0& t) : pVtbl(g_00000001417FF078_Base)
{
    nCachedSize = 0;
    aHasBits[0] = 0;
    nKey = 0;
    reinterpret_cast<Message_0000000141409340*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141409340&>(t));
    pVtbl = g_00000001417FF078;
}
struct Fn_1413703C0
{
    Service_1413703C0* pService;            // 0x00
    unsigned long long nKey;                // 0x08
    Request_1413703C0 tRequest;             // 0x10
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorRaw_1413703C0;
struct AllocatorVtbl_1413703C0
{
    void* pfnSlot0;
    void* (*pfnAlloc)(AllocatorRaw_1413703C0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorRaw_1413703C0
{
    AllocatorVtbl_1413703C0* pVtbl;
};
extern const char g_0000000141717548[];   // 0x0000000141717548
// iblis: differs the others declare it as void*[], this function needs the members
extern const char g_00000001417FF410[];   // 0x00000001417FF410
// iblis: differs the others declare it as void*[], this function needs the members
struct ImplBase_1413703C0
{
    const void* pVtbl;                      // 0x00

    ImplBase_1413703C0() : pVtbl(g_0000000141717548) {}
};
struct Impl_1413703C0 : ImplBase_1413703C0
{
    Fn_1413703C0 tFn;                       // 0x08

    Impl_1413703C0(const Fn_1413703C0& t) : tFn(t) { pVtbl = g_00000001417FF410; }
};
struct Callback2_1413703C0 : Callback_1413703C0
{
    Callback2_1413703C0(const Fn_1413703C0& t)
    {
        aWords[0] = 1;
        AllocatorRaw_1413703C0* pAllocator = reinterpret_cast<AllocatorRaw_1413703C0*>(sub_0000000140BB4BD0());
        void* (*pfnAlloc)(AllocatorRaw_1413703C0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        void* pWhere = pfnAlloc(pAllocator, sizeof(Impl_1413703C0), 16);
        if (pWhere != this)
            aWords[0] = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl_1413703C0(t);
    }
};

inline Callback2_1413703C0 Make_1413703C0(Service_1413703C0* p, unsigned long long n, const Request_1413703C0& t) { return Callback2_1413703C0(Fn_1413703C0{p, n, t}); }

// Asks the server to take a key back from an open group.
// 0x00000001413703C0
void sub_00000001413703C0(Service_1413703C0* pService, unsigned long long nKey)
{
    Guard_1413703C0 tGuard(pService->GetLock());
    if (!pService->bReady)
        return;
    Node_1413703C0* pNode = pService->Find(nKey);
    if (!pNode || !pNode->pGroup->bOpen)
        return;
    Request_1413703C0 tRequest;
    tRequest.SetKey(nKey);
    pService->tClient.sub_0000000141401670(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_1413703C0&&>(Make_1413703C0(pService, nKey, tRequest))));
}
