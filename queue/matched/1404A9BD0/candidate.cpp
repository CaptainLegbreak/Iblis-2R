#include <new>

struct IAllocator_1404A9BD0;
IAllocator_1404A9BD0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1404A9BD0;
typedef void* (*AllocFn_1404A9BD0)(AllocatorRaw_1404A9BD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1404A9BD0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1404A9BD0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1404A9BD0
{
    AllocatorVtbl_1404A9BD0* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

// The value: a 32-bit field and a reference to something, both empty in a new node.
struct Reference_1404A9BD0
{
    void* pObject;                          // 0x00
};
struct Value_1404A9BD0
{
    int nFirst;                             // 0x00
    Reference_1404A9BD0 tSecond;            // 0x08

    Value_1404A9BD0() : nFirst(0), tSecond() {}
};

struct Node_1404A9BD0
{
    Node_1404A9BD0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1404A9BD0 tValue;                  // 0x10
};

static inline unsigned long long Hash_1404A9BD0(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1404A9BD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404A9BD0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Value_1404A9BD0* sub_00000001404A9BD0(const unsigned long long& nKeyRef);
};

// Returns the value for the key, adding an empty one at the front of its bucket if the key is new.
// 0x00000001404A9BD0
Value_1404A9BD0* Map_1404A9BD0::sub_00000001404A9BD0(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_1404A9BD0** ppBucket = &ppBuckets[Hash_1404A9BD0(nKeyRef) & (nBucketCount - 1)];
    Node_1404A9BD0** ppSlot = ppBucket;
    for (Node_1404A9BD0* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1404A9BD0* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1404A9BD0* pAllocator = (AllocatorRaw_1404A9BD0*)sub_0000000140B3AC60();
        AllocFn_1404A9BD0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1404A9BD0*)pfnAlloc(pAllocator, sizeof(Node_1404A9BD0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        new (&pNode->tValue) Value_1404A9BD0();
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
