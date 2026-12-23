// operator[] of the global int map at 0x141A888A0 (LTCG propagated the map's address into the body; the map pointer
// argument is only passed through to the rehash): finds the key's node, or pushes a new zero-valued node at the
// front of its bucket, counts it and lets the map grow. Returns the value.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVTable_14067ACF0
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Value_14067ACF0
{
    int a[4];
    int n10;
};

struct Node_14067ACF0
{
    Node_14067ACF0* pNext;                   // 0x00
    int nKey;                                // 0x08
    Value_14067ACF0 tValue;                  // 0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;         // 0x00
    Node_14067ACF0** ppBuckets;              // 0x08
    unsigned long long nSize;                // 0x10
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern unsigned long long g_0000000141A888A0;   // 0x0000000141A888A0
void sub_000000014067B0A0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014067B0A0
bool sub_000000014067AE00();   // 0x000000014067AE00

// 0x000000014067ACF0
Value_14067ACF0* sub_000000014067ACF0(BlzIntHashTable* pUnused, const int* pKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>((char*)&g_0000000141A888A0);
    if (!pMap->ppBuckets)
        sub_000000014067B0A0(pUnused, pMap->nBucketCount);
    const int nKey = *pKey;
    Node_14067ACF0** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    Node_14067ACF0** ppLink = ppBucket;
    for (Node_14067ACF0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_14067ACF0* pFound = *ppLink;
    if (!pFound)
    {
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVTable_14067ACF0**>(pAllocator))->pfAlloc;
    Node_14067ACF0* pNode = static_cast<Node_14067ACF0*>(pfAlloc(pAllocator, sizeof(Node_14067ACF0), 16));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->tValue = Value_14067ACF0();
    *ppBucket = pNode;
    ++pMap->nSize;
    sub_000000014067AE00();
    pFound = pNode;
    }
    return &pFound->tValue;
}
