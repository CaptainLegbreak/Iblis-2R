#include <new>
// 0x0000000140C03CC0: string-keyed hash map operator[]: allocates the buckets on first use, finds the key's link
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
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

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

struct String_140C03CC0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Node_140C03CC0
{
    Node_140C03CC0* pNext;                  // 0x00
    String_140C03CC0 tKey;                  // 0x08
    String_140C03CC0 tValue;                // 0x30
};

struct Map_140C03CC0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C03CC0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000140C03CC0
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
    Node_140C03CC0** ppBuckets = pMap->ppBuckets;
    Node_140C03CC0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_140C03CC0** ppLink = reinterpret_cast<Node_140C03CC0**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_140C03CC0* pNode = static_cast<Node_140C03CC0*>(pfAlloc(pAllocator, sizeof(Node_140C03CC0), 16));
        pNode->pNext = *ppBucket;
        new (&pNode->tKey) String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(*const_cast<String_140CA9E50*>(pKey)));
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
