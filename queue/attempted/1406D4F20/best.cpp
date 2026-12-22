// blz chained_hash_table::operator[] for the map with a key of three numbers (the global at 0x141A891B0): finds the
// key's node, or adds one with a zeroed value and grows the table past its load factor. Returns the value.

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Key_1406D4F20
{
    unsigned int nFirst;                            // +0x00
    int nSecond;                                    // +0x04
    unsigned int nThird;                            // +0x08
};

struct Value_1406D4F20
{
    int aValues[9];                                 // +0x00
};

struct Node_1406D4F20
{
    Node_1406D4F20* pNext;                          // +0x00
    Key_1406D4F20 tKey;                             // +0x08
    Value_1406D4F20 tValue;                         // +0x14
};

struct BlzIntHashTable;
void sub_00000001406D5710(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x00000001406D5710

struct BlzIntHashTable
{
    unsigned long long nBucketCount;                // +0x00
    Node_1406D4F20** ppBuckets;                     // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18

    Value_1406D4F20* Get(const Key_1406D4F20& tKey);
};

struct HashTable_1406D5710;
extern HashTable_1406D5710 g_0000000141A891B0;   // 0x0000000141A891B0

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
static __forceinline void HashCombine(unsigned long long& nSeed, unsigned long long nValue)
{
    nSeed = HashKey(nSeed) ^ HashKey(nValue);
}
static __forceinline unsigned long long HashKey3(const Key_1406D4F20& tKey)
{
    unsigned long long nSeed = 0;
    HashCombine(nSeed, tKey.nFirst);
    HashCombine(nSeed, tKey.nThird);
    HashCombine(nSeed, tKey.nSecond);
    return HashKey(nSeed);
}

// 0x00000001406D4F20
Value_1406D4F20* BlzIntHashTable::Get(const Key_1406D4F20& tKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>(&g_0000000141A891B0);
    if (!pMap->ppBuckets)
        sub_00000001406D5710(this, pMap->nBucketCount);
    Node_1406D4F20** ppBucket = &pMap->ppBuckets[HashKey3(tKey) & (pMap->nBucketCount - 1)];
    Node_1406D4F20** ppLink = ppBucket;
    for (Node_1406D4F20* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (tKey.nFirst == pNode->tKey.nFirst && tKey.nSecond == pNode->tKey.nSecond && tKey.nThird == pNode->tKey.nThird)
            break;
        ppLink = &pNode->pNext;
    }
    Node_1406D4F20* pNode = *ppLink;
    if (pNode)
        return &pNode->tValue;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    pNode = static_cast<Node_1406D4F20*>(pfAlloc(pAllocator, sizeof(Node_1406D4F20), 16));
    pNode->pNext = *ppBucket;
    pNode->tKey = tKey;
    pNode->tValue = Value_1406D4F20();
    *ppBucket = pNode;
    ++pMap->nSize;
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
        sub_00000001406D5710(this, pMap->nBucketCount * 2);
    return &pNode->tValue;
}
