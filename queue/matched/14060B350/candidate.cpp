// operator[] of the global int map at 0x1419996C8 (LTCG propagated the map's address into the body; the map pointer
// argument is only passed through to the rehash): finds the key's node, or pushes a new zero-valued node at the
// front of its bucket, counts it and lets the map grow. Returns the value.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVTable_14060B350
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Value_14060B350
{
    int a[4];
    int n10;
};

struct Node_14060B350
{
    Node_14060B350* pNext;                   // 0x00
    int nKey;                                // 0x08
    Value_14060B350 tValue;                  // 0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;         // 0x00
    Node_14060B350** ppBuckets;              // 0x08
    unsigned long long nSize;                // 0x10
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern unsigned long long g_00000001419996C8;   // 0x00000001419996C8
void sub_000000014060B700(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014060B700
bool sub_000000014060B460();   // 0x000000014060B460

// 0x000000014060B350
Value_14060B350* sub_000000014060B350(BlzIntHashTable* pUnused, const int* pKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>((char*)&g_00000001419996C8);
    if (!pMap->ppBuckets)
        sub_000000014060B700(pUnused, pMap->nBucketCount);
    const int nKey = *pKey;
    Node_14060B350** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    Node_14060B350** ppLink = ppBucket;
    for (Node_14060B350* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_14060B350* pFound = *ppLink;
    if (!pFound)
    {
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVTable_14060B350**>(pAllocator))->pfAlloc;
    Node_14060B350* pNode = static_cast<Node_14060B350*>(pfAlloc(pAllocator, sizeof(Node_14060B350), 16));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->tValue = Value_14060B350();
    *ppBucket = pNode;
    ++pMap->nSize;
    sub_000000014060B460();
    pFound = pNode;
    }
    return &pFound->tValue;
}
