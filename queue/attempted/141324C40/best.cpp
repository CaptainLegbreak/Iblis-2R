typedef unsigned long long uint64_t;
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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_141324C40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Value_141324C40
{
    unsigned long long nFirst;              // 0x00
    unsigned long long nSecond;             // 0x08
};

struct Node_141324C40
{
    Node_141324C40* pNext;                  // 0x00
    String_141324C40 tKey;                  // 0x08
    Value_141324C40 tValue;                 // 0x30
};

struct Map_141324C40
{
    unsigned long long nBucketCount;        // 0x00
    Node_141324C40** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

static __forceinline Node_141324C40* NewNode_141324C40(Node_141324C40* pNext, const String_140CA9E50* pKey)
{
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_141324C40* pNode = static_cast<Node_141324C40*>(pfAlloc(pAllocator, sizeof(Node_141324C40), 16));
    pNode->pNext = pNext;
    sub_000000014005CDA0(&pNode->tKey, pKey->pData, pKey->nSize);
    pNode->tValue.nFirst = 0;
    pNode->tValue.nSecond = 0;
    return pNode;
}

// string-keyed hash map operator[] whose value is two zeroed qwords; grows the buckets past the load factor.
// 0x0000000141324C40
Value_141324C40* sub_0000000141324C40(Map_141324C40* pMap, const String_140CA9E50* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
    Node_141324C40** ppBuckets = pMap->ppBuckets;
    Node_141324C40** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_141324C40** ppLink = reinterpret_cast<Node_141324C40**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (*ppLink)
        return &(*ppLink)->tValue;
    Node_141324C40* pNode = NewNode_141324C40(*ppBucket, pKey);
    *ppBucket = pNode;
    ++pMap->nSize;
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount * 2);
    return &pNode->tValue;
}
