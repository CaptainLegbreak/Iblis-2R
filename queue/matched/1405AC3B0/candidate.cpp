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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct StringView_0000000140077380
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
struct Node_0000000140077380;
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct Value_1405AC3B0
{
    int nId;                                // 0x00
    int nFlags;                             // 0x04
};

struct Node_1405AC3B0
{
    Node_1405AC3B0* pNext;                  // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    Value_1405AC3B0 tValue;                 // 0x18
};

struct Map_1405AC3B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405AC3B0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// String-keyed hash map operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, value -1 / 0xF0000}, then doubles the buckets past the load factor.
// 0x00000001405AC3B0
Value_1405AC3B0* sub_00000001405AC3B0(Map_1405AC3B0* pMap, const StringView_0000000140077380* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBucketCount);
    Node_1405AC3B0** ppBuckets = pMap->ppBuckets;
    Node_1405AC3B0** ppBucket = &ppBuckets[sub_000000014005F960(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    // LTCG dropped the table argument here: the original leaves the bucket mask in rcx
    Node_1405AC3B0* pLink = reinterpret_cast<Node_1405AC3B0*>(sub_0000000140077380(pMap, reinterpret_cast<Node_0000000140077380*>(ppBucket), pKey));
    Node_1405AC3B0* pFound = pLink->pNext;
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_1405AC3B0* pNode = static_cast<Node_1405AC3B0*>(pfAlloc(pAllocator, sizeof(Node_1405AC3B0), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey.pData = pKey->pData;
        pNode->tKey.nSize = pKey->nSize;
        pNode->tValue.nId = -1;
        pNode->tValue.nFlags = 0xF0000;
        *ppBucket = pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBucketCount * 2);
        pFound = pNode;
    }
    return &pFound->tValue;
}
