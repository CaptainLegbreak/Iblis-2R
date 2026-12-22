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

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct StringView_0000000140086090
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Node_0000000140086090;
Node_0000000140086090* sub_0000000140086090(void* pTable, Node_0000000140086090* pBefore, const StringView_0000000140086090* pKey);   // 0x0000000140086090

struct Value_14061BCC0
{
    unsigned short nFirst;                  // 0x00
    unsigned short nSecond;                 // 0x02
    unsigned short nThird;                  // 0x04
};

struct Node_14061BCC0
{
    Node_14061BCC0* pNext;                  // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    Value_14061BCC0 tValue;                 // 0x18
};

struct Map_14061BCC0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061BCC0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// String-view-keyed hash map operator[]: allocates the buckets on first use, finds the key's link and when missing
// inserts a node {next, key, value {1, 0xFFFF, 0}}, then grows the buckets past the load factor.
// 0x000000014061BCC0
Value_14061BCC0* sub_000000014061BCC0(Map_14061BCC0* pMap, const StringView_0000000140086090* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
    Node_14061BCC0** ppBuckets = pMap->ppBuckets;
    Node_14061BCC0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_14061BCC0** ppLink = reinterpret_cast<Node_14061BCC0**>(sub_0000000140086090(0, reinterpret_cast<Node_0000000140086090*>(ppBucket), pKey));
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_14061BCC0* pNode = static_cast<Node_14061BCC0*>(pfAlloc(pAllocator, sizeof(Node_14061BCC0), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey = *pKey;
        pNode->tValue.nFirst = 1;
        pNode->tValue.nSecond = 0xFFFF;
        pNode->tValue.nThird = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount * 2);
        return &pNode->tValue;
    }
    return &(*ppLink)->tValue;
}
