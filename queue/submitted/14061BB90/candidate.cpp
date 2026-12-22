// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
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
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct StringView_0000000140086090
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
struct Node_0000000140086090;
Node_0000000140086090* sub_0000000140086090(void* pTable, Node_0000000140086090* pBefore, const StringView_0000000140086090* pKey);   // 0x0000000140086090

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Value_14061BB90
{
    int nId;                                // 0x00
    int nFlags;                             // 0x04
};

struct Node_14061BB90
{
    Node_14061BB90* pNext;                  // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    Value_14061BB90 tValue;                 // 0x18
};

struct Map_14061BB90
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061BB90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// String-keyed hash map operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, value -1 / 0xF0000}, then doubles the buckets past the load factor.
// 0x000000014061BB90
Value_14061BB90* sub_000000014061BB90(Map_14061BB90* pMap, const StringView_0000000140086090* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
    Node_14061BB90** ppBuckets = pMap->ppBuckets;
    Node_14061BB90** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    // LTCG dropped the table argument here: the original leaves the bucket mask in rcx
    Node_14061BB90* pLink = reinterpret_cast<Node_14061BB90*>(sub_0000000140086090(pMap, reinterpret_cast<Node_0000000140086090*>(ppBucket), pKey));
    Node_14061BB90* pFound = pLink->pNext;
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_14061BB90* pNode = static_cast<Node_14061BB90*>(pfAlloc(pAllocator, sizeof(Node_14061BB90), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey.pData = pKey->pData;
        pNode->tKey.nSize = pKey->nSize;
        pNode->tValue.nId = -1;
        pNode->tValue.nFlags = 0xF0000;
        *ppBucket = pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount * 2);
        pFound = pNode;
    }
    return &pFound->tValue;
}
