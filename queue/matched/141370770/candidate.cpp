#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Lock_141370770
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370770
{
    Lock_141370770* p;

    Guard_141370770(Lock_141370770* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370770() { p->Leave(); }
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
    void sub_00000001414019A0(void* pTarget, Payload_1413832F0& tHandler);   // 0x00000001414019A0

    char unk0x00[0x28];
};

struct Target_141370770
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370770
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370770()
    {
        Target_141370770* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370770*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370770*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Iterator_141371730
{
    struct Node_141370770* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370770
{
    virtual void Slot0();
    virtual void Unused();
};
struct Service_141370770
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370770 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370770* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370770* GetLock() { return *reinterpret_cast<Lock_141370770**>(reinterpret_cast<char*>(this) + 0x28); }
};
struct Node_14136EFB0
{
    Node_14136EFB0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};
struct Set_14136EFB0
{
    char unk0x00[0x68];
    unsigned long long nBuckets;            // 0x68
    Node_14136EFB0** pBuckets;              // 0x70

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    Node_14136EFB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14136EFB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14136EFB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
// non-original: the callee's matched body stands here as a static, so that its register use is known as link-time code generation knew it.
// Whether the hash set (64-bit keys) holds the key.
// 0x000000014136EFB0
static __declspec(noinline) bool sub_000000014136EFB0(const Set_14136EFB0* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}
struct Member_141370770
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual bool IsBusy();
};
struct Group_141370770
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual Member_141370770* GetMember(unsigned long long nKey);
    char unk0x08[0x14 - 8];
    bool bOpen;                             // 0x14
};
struct Node_141370770
{
    Node_141370770* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_141370770* pGroup;               // 0x10
};
struct Text_141370770
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141370770() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    ~Text_141370770()
    {
        if ((long long)nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
extern const char g_00000001417193F0[];   // 0x00000001417193F0
struct Base_141370770
{
    virtual void Slot0();   // 0x0000000140711E00

    ~Base_141370770() {}
};
struct Request_141370770 : Base_141370770
{
    Text_141370770 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    unsigned long long nMember;             // 0x40

    Request_141370770()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_141370770() {}
    void Slot0() override;   // 0x0000000141409E30
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    void SetMember(unsigned long long n) { aHasBits[0] |= 2; nMember = n; }
};
struct Callback2_141370770 : Callback_141370770
{
    Callback2_141370770() { aWords[0] = (unsigned long long)g_00000001417193F0; }
};

// Sends a request about a member of the group that a key names, when that group is open.
// 0x0000000141370770
void sub_0000000141370770(Service_141370770* pService, unsigned long long nKey, unsigned long long nMember)
{
    Guard_141370770 tGuard(pService->GetLock());
    if (!pService->bReady)
        return;
    Node_141370770* pNode = pService->Find(nKey);
    if (!pNode)
        return;
    Group_141370770* pGroup = pNode->pGroup;
    if (!pGroup->bOpen || !sub_000000014136EFB0(reinterpret_cast<const Set_14136EFB0*>(pGroup), nMember) || pGroup->GetMember(nMember)->IsBusy())
        return;
    Request_141370770 tRequest;
    tRequest.SetKey(nKey);
    tRequest.SetMember(nMember);
    pService->tClient.sub_00000001414019A0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370770&&>(Callback2_141370770())));
}
