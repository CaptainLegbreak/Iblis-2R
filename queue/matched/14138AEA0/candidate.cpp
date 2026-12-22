// Under the owner's lock, finds the entry for a 64-bit id in the owner's hash map and passes the two values (as one
// 16-byte argument) to the entry's object.
struct Pair_14138AEA0
{
    void* pFirst;
    void* pSecond;
};

struct Target_14138AEA0;
void sub_00000001413AB9F0(Target_14138AEA0* pTarget, Pair_14138AEA0 tArgs);   // 0x00000001413AB9F0

struct Node_14138AEA0
{
    Node_14138AEA0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Target_14138AEA0* pTarget;          // 0x10
};

struct Lock_14138AEA0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

static __forceinline unsigned long long HashKey(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline Node_14138AEA0** FindLink(Node_14138AEA0** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Owner_14138AEA0
{
    char pad00[0x20];
    Lock_14138AEA0* pLock;              // 0x20
    char pad28[0x2E0 - 0x28];
    unsigned long long nBucketCount;    // 0x2E0
    Node_14138AEA0** ppBuckets;         // 0x2E8

    void sub_000000014138AEA0(unsigned long long nId, void* pFirst, void* pSecond);
};

// 0x000000014138AEA0
void Owner_14138AEA0::sub_000000014138AEA0(unsigned long long nId, void* pFirst, void* pSecond)
{
    struct Guard { Lock_14138AEA0* p; Guard(Lock_14138AEA0* q) : p(q) { p->Lock(0); } ~Guard() { p->Unlock(); } } tGuard(pLock);
    if (ppBuckets)
    {
        Node_14138AEA0** ppLink = FindLink(&ppBuckets[HashKey(nId) & (nBucketCount - 1)], nId);
        if (Node_14138AEA0* pNode = *ppLink)
        {
            Pair_14138AEA0 tArgs = { pFirst, pSecond };
            sub_00000001413AB9F0(pNode->pTarget, tArgs);
        }
    }
}
