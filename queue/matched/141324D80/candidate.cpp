// 0x0000000141324D80: string-keyed hash map erase: finds the key's link (0x140069FB0), destroys the node's value,
// frees the node through the default allocator, unlinks it and counts it out. False when the key is not there.
typedef unsigned long long uint64_t;

struct IAllocator_141324D80;
struct IAllocator_141324D80VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_141324D80* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_141324D80* pAllocator, void* pMemory);
};
struct IAllocator_141324D80
{
    const IAllocator_141324D80VTable* pVTable;
};
IAllocator_141324D80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Owner_14084BD50;
void sub_000000014084BD50(Owner_14084BD50* pThis);   // 0x000000014084BD50

struct Node_141324D80
{
    Node_141324D80* pNext;                  // 0x00
    char tValue[1];                         // 0x08
};

struct Map_141324D80
{
    unsigned long long nBucketCount;        // 0x00
    Node_141324D80** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000141324D80
int sub_0000000141324D80(Map_141324D80* pMap, const String_140CA9E50* pKey)
{
    Node_141324D80** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = sub_0000000140064860(pKey->pData, pKey->nSize);
    unsigned long long nIndex = nHash & (pMap->nBucketCount - 1);
    Node_141324D80** ppBucket = &ppBuckets[nIndex];
    Node_141324D80** ppLink = reinterpret_cast<Node_141324D80**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    Node_141324D80* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_141324D80* pNext = pNode->pNext;
    sub_000000014084BD50(reinterpret_cast<Owner_14084BD50*>(pNode->tValue));
    IAllocator_141324D80* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVTable->pfFree(pAllocator, pNode);
    *ppLink = pNext;
    --pMap->nSize;
    return 1;
}
