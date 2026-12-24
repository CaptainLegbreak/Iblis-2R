// operator[] of the global int map at 0x141999568 (LTCG propagated the map's address into the body; the map pointer
// argument is only passed through to the rehash): finds the key's node, or pushes a new zero-valued node at the
// front of its bucket, counts it and lets the map grow. Returns the value.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVTable_1405F1F50
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Value_1405F1F50
{
    int a[4];
    int n10;
};

struct Node_1405F1F50
{
    Node_1405F1F50* pNext;                   // 0x00
    int nKey;                                // 0x08
    Value_1405F1F50 tValue;                  // 0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;         // 0x00
    Node_1405F1F50** ppBuckets;              // 0x08
    unsigned long long nSize;                // 0x10
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern unsigned long long g_0000000141999568;   // 0x0000000141999568
void sub_00000001405F2310(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x00000001405F2310
bool sub_00000001405F2220();   // 0x00000001405F2220

// 0x00000001405F1F50
Value_1405F1F50* sub_00000001405F1F50(BlzIntHashTable* pUnused, const int* pKey)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>((char*)&g_0000000141999568);
    if (!pMap->ppBuckets)
        sub_00000001405F2310(pUnused, pMap->nBucketCount);
    const int nKey = *pKey;
    Node_1405F1F50** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    Node_1405F1F50** ppLink = ppBucket;
    for (Node_1405F1F50* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_1405F1F50* pFound = *ppLink;
    if (!pFound)
    {
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVTable_1405F1F50**>(pAllocator))->pfAlloc;
    Node_1405F1F50* pNode = static_cast<Node_1405F1F50*>(pfAlloc(pAllocator, sizeof(Node_1405F1F50), 16));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->tValue = Value_1405F1F50();
    *ppBucket = pNode;
    ++pMap->nSize;
    sub_00000001405F2220();
    pFound = pNode;
    }
    return &pFound->tValue;
}
