typedef unsigned long long U64;

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64 nSize, U64 nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140C028C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void DecWeak()
    {
        long n = _InterlockedExchangeAdd(&nWeaks, -1); if (n - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct Shared_140C028C0
{
    void* pObject;                          // 0x00
    RefCount_140C028C0* pControl;           // 0x08

    __forceinline ~Shared_140C028C0()
    {
        if (pControl) pControl->Release();
    }
};

struct Node_140C028C0
{
    Node_140C028C0* pNext;                  // 0x00
    U64 nKey;                               // 0x08
    Shared_140C028C0 tValue;                // 0x10
};

__forceinline Node_140C028C0** FindLink(Node_140C028C0** link, U64 key)
{
    Node_140C028C0* node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iter { Node_140C028C0* pNode; Node_140C028C0** ppBucket; Node_140C028C0** ppEnd; Iter(Node_140C028C0* a, Node_140C028C0** b, Node_140C028C0** c) : pNode(a), ppBucket(b), ppEnd(c) {} bool operator!() const { return !pNode; } };

struct Map_140C028C0
{
    U64 nBuckets;                           // 0x00
    Node_140C028C0** ppBuckets;             // 0x08
    U64 nCount;                             // 0x10

    static __forceinline U64 Hash(U64 k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    __forceinline Node_140C028C0** Bucket(U64 nKey) const { return &ppBuckets[Hash(nKey) & (nBuckets - 1)]; }
};

struct Registry_140C062C0
{
    char unk0x000000[0x554388];
    Map_140C028C0 tMap;                     // 0x554388
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

static __forceinline Node_140C028C0** Bucket(Map_140C028C0& tMap, Node_140C028C0** pp, U64 nKey) { return &pp[Map_140C028C0::Hash(nKey) & (tMap.nBuckets - 1)]; }
static __forceinline bool Has(Node_140C028C0** ppBucket, U64 nKey)
{
    for (Node_140C028C0* p = *ppBucket; p; p = p->pNext)
        if (nKey == p->nKey)
            return true;
    return false;
}
static __forceinline void EraseAt(Map_140C028C0& tMap, Node_140C028C0** ppBucket, U64 nKey)
{
    Node_140C028C0** ppLink = FindLink(ppBucket, nKey);
    Node_140C028C0* pNode = *ppLink;
    if (pNode)
    {
        Node_140C028C0* pNext = pNode->pNext;
        pNode->tValue.~Shared_140C028C0();
        sub_0000000140BB4BD0()->Free(pNode);
        *ppLink = pNext;
        --tMap.nCount;
    }
}
static __forceinline bool Remove(Map_140C028C0& tMap, U64 nKey, Node_140C028C0** pp)
{
    if (!Has(Bucket(tMap, pp, nKey), nKey)) return false;
    EraseAt(tMap, Bucket(tMap, pp, nKey), nKey);
    return true;
}

// Removes the entry with this key from the registry's map; returns whether there was one.
// 0x0000000140C028C0
bool sub_0000000140C028C0(U64 nKey)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    Node_140C028C0** ppBuckets = pRegistry->tMap.ppBuckets;
    if (ppBuckets)
        return Remove(pRegistry->tMap, nKey, ppBuckets);
    return false;
}
