struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410ECA30;
typedef void* (*AllocFn_1410ECA30)(Allocator_1410ECA30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410ECA30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410ECA30 pfnAlloc;             // 0x08
};
struct Allocator_1410ECA30
{
    AllocatorVtbl_1410ECA30* pVtbl;         // 0x00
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
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

struct Value16_140708710
{
    unsigned long long a[2];
};
struct Node_140708710 : UIntHashNode_14008B260
{
    Value16_140708710 tValue;               // +0x10
};

static inline unsigned long long Hash_1410ECA30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Entry_140708710
{
    unsigned int nKey;                      // 0x00
    Value16_140708710 tValue;               // 0x08
};
struct EntryList_140708710
{
    const Entry_140708710* pBegin;          // 0x00
    const Entry_140708710* pEnd;            // 0x08
    const Entry_140708710* begin() const { return pBegin; }
    const Entry_140708710* end() const { return pEnd; }
};

struct Map_140708710 : UIntHashTable_14008B260
{
    __forceinline void Insert(const Entry_140708710& tEntry)
    {
        unsigned long long nHash = Hash_1410ECA30(tEntry.nKey);
        if (!ppBuckets)
            sub_0000000140097280(this, nBucketCount);
        UIntHashNode_14008B260** ppSlot = &ppBuckets[nHash & (nBucketCount - 1)];
        for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (tEntry.nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (*ppSlot)
            return;
        Allocator_1410ECA30* pAllocator = (Allocator_1410ECA30*)sub_0000000140BB4BD0();
        AllocFn_1410ECA30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_140708710* pNode = (Node_140708710*)pfnAlloc(pAllocator, sizeof(Node_140708710), 0x10);
        pNode->pNext = nullptr;
        pNode->nKey = tEntry.nKey;
        pNode->tValue.a[0] = tEntry.tValue.a[0];
        pNode->tValue.a[1] = tEntry.tValue.a[1];
        *ppSlot = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140097280(this, nBucketCount * 2);
    }

    Map_140708710(EntryList_140708710 tEntries);
};

// Builds the map from a list of key and 16-byte value pairs: eight buckets to start, load factor 1, and the first
// value kept when a key repeats.
// 0x0000000140708710
Map_140708710::Map_140708710(EntryList_140708710 tEntries)
{
    nBucketCount = 8;
    nSize = 0;
    ppBuckets = nullptr;
    fMaxLoadFactor = 1.0f;
    for (const Entry_140708710& tEntry : tEntries)
        Insert(tEntry);
}
