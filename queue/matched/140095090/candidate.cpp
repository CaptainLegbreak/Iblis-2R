// 0x0000000140095090: string-keyed hash map operator[]: allocates the buckets on first use, finds the key's link
// (0x140069FB0), and when missing inserts a node {next, key, empty value string}, then grows past the load factor.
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
bool sub_0000000140095600(Hash_1405BBDA0* pHash);   // 0x0000000140095600

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_140095090
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Node_140095090
{
    Node_140095090* pNext;                  // 0x00
    String_140095090 tKey;                  // 0x08
    String_140095090 tValue;                // 0x30
};

struct Map_140095090
{
    unsigned long long nBucketCount;        // 0x00
    Node_140095090** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000140095090
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
    Node_140095090** ppBuckets = pMap->ppBuckets;
    Node_140095090** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_140095090** ppLink = reinterpret_cast<Node_140095090**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_140095090* pNode = static_cast<Node_140095090*>(pfAlloc(pAllocator, sizeof(Node_140095090), 16));
        pNode->pNext = *ppBucket;
        sub_000000014005CDA0(&pNode->tKey, pKey->pData, pKey->nSize);
        pNode->tValue.nSize = 0;
        pNode->tValue.pData = pNode->tValue.aBuffer;
        pNode->tValue.nCapacity = 0x800000000000000Full;
        pNode->tValue.pData[0] = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140095600(reinterpret_cast<Hash_1405BBDA0*>(pMap));
        return &pNode->tValue;
    }
    return &(*ppLink)->tValue;
}
