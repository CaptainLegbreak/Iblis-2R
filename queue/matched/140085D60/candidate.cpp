// A string-view-keyed hash map's operator[] for a pair of pointers: allocates the buckets on first use, finds the key's
// link (0x140086090), and when missing inserts a node {next, key, null, null}, then grows past the load factor.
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
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Set_140086D30* pHash);   // 0x0000000140086120

struct StringView_0000000140086090
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
struct Node_0000000140086090;
Node_0000000140086090* sub_0000000140086090(void* pTable, Node_0000000140086090* pBefore, const StringView_0000000140086090* pKey);   // 0x0000000140086090

struct Node_140085D60
{
    Node_140085D60* pNext;                  // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
};

struct Map_140085D60
{
    unsigned long long nBucketCount;        // 0x00
    Node_140085D60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000140085D60
void** sub_0000000140085D60(Map_140085D60* pMap, const StringView_0000000140086090* pKey)
{
    Node_140085D60** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_140085D60** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_140085D60* pNode = *reinterpret_cast<Node_140085D60**>(sub_0000000140086090(pMap, reinterpret_cast<Node_0000000140086090*>(ppBucket), pKey));
    if (!pNode)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        pNode = static_cast<Node_140085D60*>(pfAlloc(pAllocator, sizeof(Node_140085D60), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey.pData = pKey->pData;
        pNode->tKey.nSize = pKey->nSize;
        pNode->pFirst = nullptr;
        pNode->pSecond = nullptr;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140086120((Set_140086D30*)(reinterpret_cast<Hash_1405BBDA0*>(pMap)));
    }
    return &pNode->pFirst;
}
