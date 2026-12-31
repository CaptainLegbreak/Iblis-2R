struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_140666000
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct Sprite;
// A node of the map from a button's icon to the sprite it shows, which the node owns.
struct Node_140666000
{
    Node_140666000* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Sprite* pSprite;                        // 0x10
};
Node_140666000* sub_00000001406656F0(Node_140666000* pNode);   // 0x00000001406656F0
// iblis: differs types of this unit
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140666000** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_141999F90;   // 0x0000000141999F90
// iblis: differs the nodes are seen with the sprite they hold

inline unsigned long long Hash(void* const& key)
{
    unsigned long long h = (unsigned long long)key;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

// Rehashes the global map at 0x141999F90.
// 0x140666510
static __declspec(noinline) void sub_140666510(BlzHashTable* pUnused, unsigned long long nRequested)
{
    BlzHashTable* pMap = &g_141999F90;
    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    if (nMinimum < nRequested)
        nMinimum = nRequested;

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140666000** ppNewBuckets = static_cast<Node_140666000**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_140666000*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_140666000* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = Hash(pNode->pKey);
                Node_140666000** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_140666000* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    Node_140666000** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}

inline Node_140666000** FindLink(Node_140666000** link, void* key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->pKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iterator_140666000
{
    Node_140666000* pNode;                  // 0x00
    Node_140666000** ppBucket;              // 0x08
    Node_140666000** ppEnd;                 // 0x10
    Iterator_140666000(Node_140666000* node, Node_140666000** bucket, Node_140666000** end) : pNode(node), ppBucket(bucket), ppEnd(end) {}
};
struct InsertResult_140666000
{
    Iterator_140666000 it;                  // 0x00
    bool bInserted;                         // 0x18
    InsertResult_140666000(const Iterator_140666000& i, bool b) : it(i), bInserted(b) {}
};

struct SpriteMap_140666000 : BlzHashTable
{
    InsertResult_140666000 Emplace(void* const& key, Sprite*& value);
};

// Puts a button's icon with its sprite into the global map; the sprite moves into the new node.
// 0x0000000140666000
InsertResult_140666000 SpriteMap_140666000::Emplace(void* const& key, Sprite*& value)
{
    BlzHashTable& tMap = g_141999F90;
    if (!tMap.ppBuckets)
        sub_140666510(nullptr, tMap.nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_140666000**>(allocator))->Allocate;
    auto node = static_cast<Node_140666000*>(allocate(allocator, sizeof(Node_140666000), 16));
    node->pNext = nullptr;
    node->pKey = key;
    Sprite* pSprite = value;
    value = nullptr;
    node->pSprite = pSprite;
    void* const& nodeKey = node->pKey;
    auto bucket = &tMap.ppBuckets[Hash(nodeKey) & (tMap.nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        sub_00000001406656F0(node);
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140666000(Iterator_140666000(existing, bucket, tMap.ppBuckets + tMap.nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++tMap.nSize;
    const float fSize = (float)tMap.nSize;
    // Non-original: a loop that leaves no code; it keeps the load of the bucket count behind the conversion.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (fSize / (float)tMap.nBucketCount > tMap.fMaxLoadFactor)
    {
        sub_140666510(nullptr, tMap.nBucketCount * 2);
        bucket = &tMap.ppBuckets[Hash(node->pKey) & (tMap.nBucketCount - 1)];
    }
    return InsertResult_140666000(Iterator_140666000(node, bucket, tMap.ppBuckets + tMap.nBucketCount), true);
}
