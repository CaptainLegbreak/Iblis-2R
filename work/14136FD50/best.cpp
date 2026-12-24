#include <new>
#include <string.h>

struct Lock_14136FD50
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_14136FD50
{
    Lock_14136FD50* p;

    Guard_14136FD50(Lock_14136FD50* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_14136FD50() { p->Leave(); }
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
    void sub_0000000141401450(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401450

    char unk0x00[0x28];
};

struct Target_14136FD50
{
    virtual void Destroy(int nFlags);
};
struct Callback_14136FD50
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_14136FD50()
    {
        Target_14136FD50* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_14136FD50*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14136FD50*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Node_14136FD50
{
    Node_14136FD50* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nExpire;                            // 0x10
};
struct Iterator_14136FD50
{
    Node_14136FD50* pNode;                  // 0x00
    Node_14136FD50** ppBucket;              // 0x08
    Node_14136FD50** ppEnd;                 // 0x10
};
struct Map_14136FD50
{
    unsigned long long nBuckets;            // 0x00
    Node_14136FD50** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_14136FD50 Find(unsigned long long nKey);
    Iterator_14136FD50 Erase(Iterator_14136FD50 tWhere);
};
struct Listener_14136FD50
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
struct Key_14136FD50
{
    unsigned long long nValue;
    Key_14136FD50(unsigned long long n = 0) : nValue(n) {}
};

inline unsigned long long Hash_14136FD50(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
struct Service_14136FD50
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_14136FD50 tListener;           // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[0xa8 - 0x69];
    Map_14136FD50 tMap;                     // 0xA8

    Lock_14136FD50* GetLock() { return *reinterpret_cast<Lock_14136FD50**>(reinterpret_cast<char*>(this) + 0x28); }
};
inline Iterator_14136FD50 Map_14136FD50::Find(unsigned long long nKey)
{
    Node_14136FD50** ppBuckets = this->ppBuckets;
    unsigned long long nBuckets = this->nBuckets;
    if (!ppBuckets)
        return Iterator_14136FD50 {nullptr, nullptr, nullptr};
    unsigned long long nIndex = Hash_14136FD50(nKey) & (nBuckets - 1);
    Node_14136FD50** ppBucket = &ppBuckets[nIndex];
    Node_14136FD50** pp = ppBucket;
    Node_14136FD50* pNode = *pp;
    while (pNode && pNode->nKey != nKey)
    {
        pp = &pNode->pNext;
        pNode = *pp;
    }
    Iterator_14136FD50 tFound;
    tFound.pNode = *pp;
    tFound.ppBucket = ppBucket;
    tFound.ppEnd = ppBuckets + nBuckets;
    return tFound;
}
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_00000001417FF078[];   // 0x00000001417FF078
extern const char g_00000001417FF570[];   // 0x00000001417FF570

struct FileTime_14136FD50
{
    unsigned int nLow;
    unsigned int nHigh;
};
struct LargeInteger_14136FD50
{
    union
    {
        struct
        {
            unsigned int LowPart;
            unsigned int HighPart;
        };
        unsigned long long QuadPart;
    };
};
typedef void (*TimeFn_14136FD50)(FileTime_14136FD50* pTime);
extern TimeFn_14136FD50 g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Text_14136FD50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14136FD50() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Object_141409250;
void sub_0000000141409250(Object_141409250* pThis);   // 0x0000000141409250
struct Message_14136FD50
{
    const void* pVtbl;                      // 0x00
    Text_14136FD50 tUnknownFields;          // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38

    Message_14136FD50()
    {
        pVtbl = g_00000001417FF078;
        nCachedSize = 0;
        nKey = 0;
        aHasBits[0] = 0;
    }
    ~Message_14136FD50() { sub_0000000141409250(reinterpret_cast<Object_141409250*>(this)); }
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
};
struct Bound_14136FD50
{
    Service_14136FD50* pService;            // 0x00
    unsigned long long nContext;            // 0x08
};
struct ImplBase_14136FD50
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
struct Impl_14136FD50 : ImplBase_14136FD50, Bound_14136FD50
{
    Impl_14136FD50(const Bound_14136FD50& t) : Bound_14136FD50(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_14136FD50 : Callback_14136FD50
{
    Callback2_14136FD50(const Bound_14136FD50& t) { new (aWords) Impl_14136FD50(t); }
};

// 0x000000014136FD50
void sub_000000014136FD50(Service_14136FD50* pService, unsigned long long nContext, Key_14136FD50 tKey)
{
    Guard_14136FD50 tGuard(pService->GetLock());
    if (!pService->bReady)
    {
        pService->tListener.Failed(nContext, 0x50000000Cull, g_00000001415F6C40);
        return;
    }

    Iterator_14136FD50 tFound = pService->tMap.Find(tKey.nValue);
    Node_14136FD50* pNode = tFound.pNode;
    if (!pNode)
    {
        pService->tListener.Failed(nContext, 0x500000007ull, g_00000001415F6C40);
        return;
    }

    FileTime_14136FD50 tFileTime;
    g_0000000141D1CA40(&tFileTime);
    LargeInteger_14136FD50 tTicks;
    tTicks.HighPart = tFileTime.nHigh;
    tTicks.LowPart = tFileTime.nLow;
    int nNow = (int)((long long)(tTicks.QuadPart * 100 + 0x5e6684f4b3960000ULL) / 1000000000LL);
    if (pNode->nExpire < nNow)
    {
        pService->tListener.Failed(nContext, 0x500000007ull, g_00000001415F6C40);
        return;
    }
    tFound = pService->tMap.Erase(tFound);

    Message_14136FD50 tRequest;
    tRequest.SetKey(tKey.nValue);
    Bound_14136FD50 tBound = {pService, nContext};
    pService->tClient.sub_0000000141401450(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_14136FD50&&>(Callback2_14136FD50(tBound))));
}
