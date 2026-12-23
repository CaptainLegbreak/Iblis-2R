#include <new>
// 0x0000000141357E90: string-keyed hash map operator[]: allocates the buckets on first use, finds the key's link
// (0x140069FB0), and when missing inserts a node {next, key, null value}, then grows past the load factor.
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
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140095600(Set_140086D30* pHash);   // 0x0000000140095600

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_141357E90
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Node_141357E90
{
    Node_141357E90* pNext;                  // 0x00
    String_141357E90 tKey;                  // 0x08
    void* pValue;                           // 0x30
};

struct Map_141357E90
{
    unsigned long long nBucketCount;        // 0x00
    Node_141357E90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000141357E90
void** sub_0000000141357E90(Map_141357E90* pMap, const String_140CA9E50* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
    Node_141357E90** ppBuckets = pMap->ppBuckets;
    Node_141357E90** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_141357E90** ppLink = reinterpret_cast<Node_141357E90**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_141357E90* pNode = static_cast<Node_141357E90*>(pfAlloc(pAllocator, sizeof(Node_141357E90), 16));
        pNode->pNext = *ppBucket;
        new (&pNode->tKey) String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(*const_cast<String_140CA9E50*>(pKey)));
        pNode->pValue = nullptr;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140095600((Set_140086D30*)(reinterpret_cast<Hash_1405BBDA0*>(pMap)));
        return &pNode->pValue;
    }
    return &(*ppLink)->pValue;
}
