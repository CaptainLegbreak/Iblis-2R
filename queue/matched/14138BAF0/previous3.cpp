// Under the owner's lock, finds the entry for a 64-bit id in the owner's hash map and adds a range of values to the
// entry's object, which is set up with kind 0xC8 first when it isn't ready yet.
struct Stream_1413A34F0
{
    char _unk0x00[0x20];
    bool bReady;                            // 0x20
};

// A hash table's settings: bucket count 8, no buckets yet, max load factor 1.
struct Desc_1413A3390
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_1413A3390() { fScale = 1.0f; pSecond = 0; pFirst = 0; nStride = 8; }
};

void SendHeaders(Stream_1413A34F0* pObject, int nKind, Desc_1413A3390* pDesc);   // 0x00000001413A3200
void sub_0000000140095510(Desc_1413A3390* pDesc);   // 0x0000000140095510
// iblis: differs the hash table's destructor: only the table is passed here
void sub_00000001413A34F0(Stream_1413A34F0* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413A34F0

struct Target_14138BAF0
{
    char pad00[0x20];
    Stream_1413A34F0* pObject;          // 0x20
};

struct Node_14138BAF0
{
    Node_14138BAF0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Target_14138BAF0* pTarget;          // 0x10
};

struct Lock_14138BAF0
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

static __forceinline Node_14138BAF0** FindLink(Node_14138BAF0** link, unsigned long long key)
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

struct Owner_14138BAF0
{
    char pad00[0x20];
    Lock_14138BAF0* pLock;              // 0x20
    char pad28[0x320 - 0x28];
    unsigned long long nBucketCount;    // 0x320
    Node_14138BAF0** ppBuckets;         // 0x328

    void sub_000000014138BAF0(unsigned long long nId, void* pBegin, void* pEnd);
};

// 0x000000014138BAF0
void Owner_14138BAF0::sub_000000014138BAF0(unsigned long long nId, void* pBegin, void* pEnd)
{
    struct Guard { Lock_14138BAF0* p; Guard(Lock_14138BAF0* q) : p(q) { p->Lock(0); } ~Guard() { p->Unlock(); } } tGuard(pLock);
    if (ppBuckets)
    {
        Node_14138BAF0** ppLink = FindLink(&ppBuckets[HashKey(nId) & (nBucketCount - 1)], nId);
        if (Node_14138BAF0* pNode = *ppLink)
        {
            Stream_1413A34F0* pObject = pNode->pTarget->pObject;
            if (!pObject->bReady)
            {
                Desc_1413A3390 desc;
                SendHeaders(pObject, 0xC8, &desc);
                sub_0000000140095510(&desc);
            }
            sub_00000001413A34F0(pObject, (const char*)pBegin, (unsigned long long)pEnd);
        }
    }
}
