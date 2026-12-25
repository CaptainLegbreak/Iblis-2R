// Under the owner's lock, finds the entry for a 64-bit id in the owner's hash map and passes the two values (as one
// 16-byte argument) to the entry's object.
struct Pair_1412FC570
{
    void* pFirst;
    void* pSecond;
};

struct Target_1412FC570;
void Send(Target_1412FC570* pTarget, Pair_1412FC570 tArgs);   // 0x000000014131D080
// iblis: differs the pair is two pointers here; the definition takes the same sixteen bytes as a text view

struct Node_1412FC570
{
    Node_1412FC570* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Target_1412FC570* pTarget;          // 0x10
};

struct Lock_1412FC570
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

static __forceinline Node_1412FC570** FindLink(Node_1412FC570** link, unsigned long long key)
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

struct Owner_1412FC570
{
    char pad00[0x20];
    Lock_1412FC570* pLock;              // 0x20
    char pad28[0x2E8 - 0x28];
    unsigned long long nBucketCount;    // 0x2E0
    Node_1412FC570** ppBuckets;         // 0x2F0

    void sub_00000001412FC570(unsigned long long nId, void* pFirst, void* pSecond);
};

// 0x00000001412FC570
void Owner_1412FC570::sub_00000001412FC570(unsigned long long nId, void* pFirst, void* pSecond)
{
    struct Guard { Lock_1412FC570* p; Guard(Lock_1412FC570* q) : p(q) { p->Lock(0); } ~Guard() { p->Unlock(); } } tGuard(pLock);
    if (ppBuckets)
    {
        Node_1412FC570** ppLink = FindLink(&ppBuckets[HashKey(nId) & (nBucketCount - 1)], nId);
        if (Node_1412FC570* pNode = *ppLink)
        {
            Pair_1412FC570 tArgs = { pFirst, pSecond };
            Send(pNode->pTarget, tArgs);
        }
    }
}
