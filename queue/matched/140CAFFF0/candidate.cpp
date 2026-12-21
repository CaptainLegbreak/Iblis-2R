// The int-keyed hash map's operator[] for 8-byte values: finds the key's node, or adds one with a zero value at the
// head of its bucket (growing the table when it passes its load factor), and returns the value's address.
struct BlzIntHashNode_140CAFFF0
{
    BlzIntHashNode_140CAFFF0* pNext;        // 0x00
    int nKey;                               // 0x08
    long long nValue;                       // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode_140CAFFF0** ppBuckets;   // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Hash_1405BBDA0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140097090_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140097090
bool sub_0000000140CB0100(Hash_1405BBDA0* pHash);   // 0x0000000140CB0100

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorTable_140CAFFF0
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

inline unsigned long long Hash_140CAFFF0(const int& nKey)
{
    unsigned long long x = static_cast<long long>(nKey);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline BlzIntHashNode_140CAFFF0** FindLink_140CAFFF0(BlzIntHashNode_140CAFFF0** ppLink, int nKey)
{
    BlzIntHashNode_140CAFFF0* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

inline BlzIntHashNode_140CAFFF0* GetNode_140CAFFF0(BlzIntHashTable* pMap, const int* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140097090_Rehash(pMap, pMap->nBucketCount);
    BlzIntHashNode_140CAFFF0** ppBucket = &pMap->ppBuckets[Hash_140CAFFF0(*pKey) & (pMap->nBucketCount - 1)];
    BlzIntHashNode_140CAFFF0** ppLink = FindLink_140CAFFF0(ppBucket, *pKey);
    if (!*ppLink)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = (*reinterpret_cast<AllocatorTable_140CAFFF0**>(pAllocator))->pfnAllocate;
        BlzIntHashNode_140CAFFF0* pNode = static_cast<BlzIntHashNode_140CAFFF0*>(pfnAllocate(pAllocator, 24, 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = *pKey;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140CB0100(reinterpret_cast<Hash_1405BBDA0*>(pMap));
        return pNode;
    }
    return *ppLink;
}

// 0x0000000140CAFFF0
long long* sub_0000000140CAFFF0(BlzIntHashTable* pMap, const int* pKey)
{
    return &GetNode_140CAFFF0(pMap, pKey)->nValue;
}
