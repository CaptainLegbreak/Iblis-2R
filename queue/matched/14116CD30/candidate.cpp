#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_14116CD30;
typedef void* (*AllocFn_14116CD30)(Allocator_14116CD30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14116CD30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14116CD30 pfnAlloc;             // 0x08
};
struct Allocator_14116CD30
{
    AllocatorVtbl_14116CD30* pVtbl;         // 0x00
};

struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Node_14116CD30 : UIntHashNode_14008B260
{
    unsigned long long aPayload[12];         // 0x10, moved by 0x141267200
};
struct Entry_14116CD30
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[12];         // 0x08
};
struct Message_00000001412684B0
{
    Message_00000001412684B0(const Message_00000001412684B0& from);   // 0x0000000141267200
};
struct HashSet_14116CD30 : UIntHashTable_14008B260
{
    struct InsertResult_14116CD30 sub_000000014116CD30(Entry_14116CD30& tEntry);
};
struct Iterator_14116CD30
{
    Iterator_14116CD30(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_14116CD30
{
    InsertResult_14116CD30(const Iterator_14116CD30& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14116CD30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280

static inline unsigned long long Hash_14116CD30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Moves the entry into the hash map if its key isn't there, allocating the buckets on first use and doubling them
// when the map gets too full; returns where the key is and whether it was inserted.
// 0x000000014116CD30
InsertResult_14116CD30 HashSet_14116CD30::sub_000000014116CD30(Entry_14116CD30& tEntry)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    UIntHashNode_14008B260** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14008B260** ppBucket = &ppTable[Hash_14116CD30(nKey) & (nCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_14116CD30(Iterator_14116CD30(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_14116CD30* pAllocator = (Allocator_14116CD30*)sub_0000000140BB4BD0();
    AllocFn_14116CD30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14116CD30* pNode = (Node_14116CD30*)pfnAlloc(pAllocator, sizeof(Node_14116CD30), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    ((unsigned long long*)new (pNode->aPayload) Message_00000001412684B0(*(const Message_00000001412684B0*)tEntry.aPayload));
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140097280(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_14116CD30(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14116CD30(Iterator_14116CD30(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
