// operator[] of the global int map at 0x141A88740 (LTCG propagated the map's address into the body; the map pointer
// argument is only passed through to the rehash): finds the key's node, or pushes a new zero-valued node at the
// front of its bucket, counts it and lets the map grow. Returns the value.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVTable_140661910
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Value_140661910
{
    int a[4];
    int n10;
};

struct Node_140661910
{
    Node_140661910* pNext;                   // 0x00
    int nKey;                                // 0x08
    Value_140661910 tValue;                  // 0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;         // 0x00
    Node_140661910** ppBuckets;              // 0x08
    unsigned long long nSize;                // 0x10
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern unsigned long long g_0000000141A88740;   // 0x0000000141A88740
void sub_0000000140661C50(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140661C50
bool sub_0000000140661B60();   // 0x0000000140661B60

// 0x0000000140661910
Value_140661910* sub_0000000140661910(BlzIntHashTable* pUnused, const int* pKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>((char*)&g_0000000141A88740);
    if (!pMap->ppBuckets)
        sub_0000000140661C50(pUnused, pMap->nBucketCount);
    const int nKey = *pKey;
    Node_140661910** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    Node_140661910** ppLink = ppBucket;
    for (Node_140661910* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_140661910* pFound = *ppLink;
    if (!pFound)
    {
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVTable_140661910**>(pAllocator))->pfAlloc;
    Node_140661910* pNode = static_cast<Node_140661910*>(pfAlloc(pAllocator, sizeof(Node_140661910), 16));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->tValue = Value_140661910();
    *ppBucket = pNode;
    ++pMap->nSize;
    sub_0000000140661B60();
    pFound = pNode;
    }
    return &pFound->tValue;
}
