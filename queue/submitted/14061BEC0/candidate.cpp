// A string-view-keyed hash map's operator[] for a 16-bit value: allocates the buckets on first use, finds the key's
// link (0x140086090), and when missing inserts a node {next, key, 0}, then doubles the buckets past the load factor (inlined here).
typedef unsigned long long uint64_t;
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

struct Node_14061BEC0
{
    Node_14061BEC0* pNext;                  // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    unsigned short nValue;                  // 0x18
};

struct Map_14061BEC0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061BEC0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x000000014061BEC0
unsigned short* sub_000000014061BEC0(Map_14061BEC0* pMap, const StringView_0000000140086090* pKey)
{
    Node_14061BEC0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_14061BEC0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_14061BEC0* pNode = *reinterpret_cast<Node_14061BEC0**>(sub_0000000140086090(pMap, reinterpret_cast<Node_0000000140086090*>(ppBucket), pKey));
    if (!pNode)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        pNode = static_cast<Node_14061BEC0*>(pfAlloc(pAllocator, sizeof(Node_14061BEC0), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey.pData = pKey->pData;
        pNode->tKey.nSize = pKey->nSize;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount * 2);
    }
    return &pNode->nValue;
}
