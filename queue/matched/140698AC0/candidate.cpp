struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_141068750;
typedef void* (*AllocFn_141068750)(Allocator_141068750* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141068750
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141068750 pfnAlloc;             // 0x08
};
struct Allocator_141068750
{
    AllocatorVtbl_141068750* pVtbl;         // 0x00
};

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

struct Value16_140698AC0
{
    unsigned long long a[2];
};
struct Node_140698AC0 : UIntHashNode_14007C1C0
{
    Value16_140698AC0 tValue;               // +0x10
};

static inline unsigned long long Hash_141068750(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Entry_140698AC0
{
    unsigned int nKey;                      // 0x00
    Value16_140698AC0 tValue;               // 0x08
};
struct EntryList_140698AC0
{
    const Entry_140698AC0* pBegin;          // 0x00
    const Entry_140698AC0* pEnd;            // 0x08
    const Entry_140698AC0* begin() const { return pBegin; }
    const Entry_140698AC0* end() const { return pEnd; }
};

struct Map_140698AC0 : UIntHashTable_14007C1C0
{
    __forceinline void Insert(const Entry_140698AC0& tEntry)
    {
        unsigned long long nHash = Hash_141068750(tEntry.nKey);
        if (!ppBuckets)
            sub_0000000140086C30(this, nBucketCount);
        UIntHashNode_14007C1C0** ppSlot = &ppBuckets[nHash & (nBucketCount - 1)];
        for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (tEntry.nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (*ppSlot)
            return;
        Allocator_141068750* pAllocator = (Allocator_141068750*)sub_0000000140B3AC60();
        AllocFn_141068750 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_140698AC0* pNode = (Node_140698AC0*)pfnAlloc(pAllocator, sizeof(Node_140698AC0), 0x10);
        pNode->pNext = nullptr;
        pNode->nKey = tEntry.nKey;
        pNode->tValue.a[0] = tEntry.tValue.a[0];
        pNode->tValue.a[1] = tEntry.tValue.a[1];
        *ppSlot = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140086C30(this, nBucketCount * 2);
    }

    Map_140698AC0(EntryList_140698AC0 tEntries);
};

// Builds the map from a list of key and 16-byte value pairs: eight buckets to start, load factor 1, and the first
// value kept when a key repeats.
// 0x0000000140698AC0
Map_140698AC0::Map_140698AC0(EntryList_140698AC0 tEntries)
{
    nBucketCount = 8;
    nSize = 0;
    ppBuckets = nullptr;
    fMaxLoadFactor = 1.0f;
    for (const Entry_140698AC0& tEntry : tEntries)
        Insert(tEntry);
}
