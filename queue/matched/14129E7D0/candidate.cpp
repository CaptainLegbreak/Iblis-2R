// 0x000000014129E7D0: string-keyed hash map erase: finds the key's link (0x140064A60), destroys the node's value,
// frees the node through the default allocator, unlinks it and counts it out. False when the key is not there.
typedef unsigned long long uint64_t;

struct IAllocator_14129E7D0;
struct IAllocator_14129E7D0VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_14129E7D0* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_14129E7D0* pAllocator, void* pMemory);
};
struct IAllocator_14129E7D0
{
    const IAllocator_14129E7D0VTable* pVTable;
};
IAllocator_14129E7D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Owner_1407DAC10;
void sub_00000001407DAC10(Owner_1407DAC10* pThis);   // 0x00000001407DAC10

struct Node_14129E7D0
{
    Node_14129E7D0* pNext;                  // 0x00
    char tValue[1];                         // 0x08
};

struct Map_14129E7D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14129E7D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x000000014129E7D0
int sub_000000014129E7D0(Map_14129E7D0* pMap, const String_140C2E2D0* pKey)
{
    Node_14129E7D0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = sub_000000014005F960(pKey->pData, pKey->nSize);
    unsigned long long nIndex = nHash & (pMap->nBucketCount - 1);
    Node_14129E7D0** ppBucket = &ppBuckets[nIndex];
    Node_14129E7D0** ppLink = reinterpret_cast<Node_14129E7D0**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), pKey));
    Node_14129E7D0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_14129E7D0* pNext = pNode->pNext;
    sub_00000001407DAC10(reinterpret_cast<Owner_1407DAC10*>(pNode->tValue));
    IAllocator_14129E7D0* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVTable->pfFree(pAllocator, pNode);
    *ppLink = pNext;
    --pMap->nSize;
    return 1;
}
