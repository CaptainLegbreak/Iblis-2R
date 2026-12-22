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

struct String_1413A7FB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct InnerMap_1413A7FB0
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    int nPad;                               // 0x1C
};

struct Value_1413A7FB0
{
    unsigned long long a0[4];               // 0x00
    InnerMap_1413A7FB0 tMap;                // 0x20
};

struct Node_1413A7FB0
{
    Node_1413A7FB0* pNext;                  // 0x00
    String_1413A7FB0 tKey;                  // 0x08
    Value_1413A7FB0 tValue;                 // 0x30
};

struct Map_1413A7FB0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A7FB0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// string-keyed hash map operator[] whose value holds four zeroed qwords and an empty inner hash map (8 buckets, load 1.0); grows the buckets past the load factor.
// 0x00000001413A7FB0
Value_1413A7FB0* sub_00000001413A7FB0(Map_1413A7FB0* pMap, const String_140CA9E50* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
    Node_1413A7FB0** ppBuckets = pMap->ppBuckets;
    Node_1413A7FB0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_1413A7FB0** ppLink = reinterpret_cast<Node_1413A7FB0**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    Node_1413A7FB0* pNode = *ppLink;
    if (!pNode)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        pNode = static_cast<Node_1413A7FB0*>(pfAlloc(pAllocator, sizeof(Node_1413A7FB0), 16));
        pNode->pNext = *ppBucket;
        sub_000000014005CDA0(&pNode->tKey, pKey->pData, pKey->nSize);
        *(unsigned long long*)&pNode->tValue.tMap.fMaxLoadFactor = 0;
        pNode->tValue.a0[0] = 0;
        pNode->tValue.a0[1] = 0;
        pNode->tValue.a0[2] = 0;
        pNode->tValue.a0[3] = 0;
        pNode->tValue.tMap.nBucketCount = 8;
        pNode->tValue.tMap.nSize = 0;
        pNode->tValue.tMap.ppBuckets = 0;
        pNode->tValue.tMap.fMaxLoadFactor = 1.0f;
        *ppBucket = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount * 2);
    }
    return &pNode->tValue;
}
