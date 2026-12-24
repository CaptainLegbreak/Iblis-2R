// Under the owner's lock, finds the entry for a 64-bit id in the owner's hash map and adds a range of values to the
// entry's object, which is set up with kind 0xC8 first when it isn't ready yet.
struct Object_141314650
{
    char _unk0x00[0x20];
    bool bReady;                            // 0x20
};

// A hash table's settings: bucket count 8, no buckets yet, max load factor 1.
struct Desc_141314650
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_141314650() { fScale = 1.0f; pSecond = 0; pFirst = 0; nStride = 8; }
};

void SendHeaders(Object_141314650* pObject, int nKind, Desc_141314650* pDesc);   // 0x00000001413144C0
void sub_0000000140084B00(Desc_141314650* pDesc);   // 0x0000000140084B00
// iblis: differs the hash table's destructor: only the table is passed here
void sub_00000001413147B0(Object_141314650* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413147B0

struct Target_1412FD0C0
{
    char pad00[0x20];
    Object_141314650* pObject;          // 0x20
};

struct Node_1412FD0C0
{
    Node_1412FD0C0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Target_1412FD0C0* pTarget;          // 0x10
};

struct Lock_1412FD0C0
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

static __forceinline Node_1412FD0C0** FindLink(Node_1412FD0C0** link, unsigned long long key)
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

struct Owner_1412FD0C0
{
    char pad00[0x20];
    Lock_1412FD0C0* pLock;              // 0x20
    char pad28[0x328 - 0x28];
    unsigned long long nBucketCount;    // 0x320
    Node_1412FD0C0** ppBuckets;         // 0x328

    void sub_00000001412FD0C0(unsigned long long nId, void* pBegin, void* pEnd);
};

// 0x00000001412FD0C0
void Owner_1412FD0C0::sub_00000001412FD0C0(unsigned long long nId, void* pBegin, void* pEnd)
{
    struct Guard { Lock_1412FD0C0* p; Guard(Lock_1412FD0C0* q) : p(q) { p->Lock(0); } ~Guard() { p->Unlock(); } } tGuard(pLock);
    if (ppBuckets)
    {
        Node_1412FD0C0** ppLink = FindLink(&ppBuckets[HashKey(nId) & (nBucketCount - 1)], nId);
        if (Node_1412FD0C0* pNode = *ppLink)
        {
            Object_141314650* pObject = pNode->pTarget->pObject;
            if (!pObject->bReady)
            {
                Desc_141314650 desc;
                SendHeaders(pObject, 0xC8, &desc);
                sub_0000000140084B00(&desc);
            }
            sub_00000001413147B0(pObject, (const char*)pBegin, (unsigned long long)pEnd);
        }
    }
}
