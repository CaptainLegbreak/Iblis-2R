struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1401405B0;
typedef void* (*AllocFn_1401405B0)(Allocator_1401405B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1401405B0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1401405B0 pfnAlloc;             // 0x08
};
struct Allocator_1401405B0
{
    AllocatorVtbl_1401405B0* pVtbl;         // 0x00
};

struct Node_1401405B0
{
    Node_1401405B0* pNext;                  // +0x00
    unsigned char nKey;                             // +0x08
};
struct Table_1401405B0
{
    unsigned long long nBucketCount;                // +0x00
    Node_1401405B0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Hash_1405BBDA0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct HashSet_1401405B0 : Table_1401405B0
{
    struct InsertResult_1401405B0 sub_00000001401405B0(const unsigned char& nKey);
};
struct Iterator_1401405B0
{
    Iterator_1401405B0(Node_1401405B0* pN, Node_1401405B0** ppB, Node_1401405B0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_1401405B0* pNode;                  // 0x00
    Node_1401405B0** ppBucket;              // 0x08
    Node_1401405B0** ppEnd;                 // 0x10
};
struct InsertResult_1401405B0
{
    InsertResult_1401405B0(const Iterator_1401405B0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1401405B0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct ByteHashTable_97460;
void sub_0000000140097460_Rehash(ByteHashTable_97460* pTable, unsigned long long nBucketCount);   // 0x0000000140097460
bool sub_0000000140097DE0(Hash_1405BBDA0* pHash);   // 0x0000000140097DE0

static inline unsigned long long Hash_1401405B0(unsigned char nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Inserts the key into the hash set if it isn't there, allocating the buckets on first use and growing the table
// when it gets too full; returns where the key is and whether it was inserted.
// 0x00000001401405B0
InsertResult_1401405B0 HashSet_1401405B0::sub_00000001401405B0(const unsigned char& nKeyRef)
{
    if (!ppBuckets)
        sub_0000000140097460_Rehash(reinterpret_cast<ByteHashTable_97460*>(this), nBucketCount);
    Node_1401405B0** ppTable = ppBuckets;
    unsigned char nKey = nKeyRef;
    unsigned long long nCount = nBucketCount;
    Node_1401405B0** ppBucket = &ppTable[Hash_1401405B0(nKey) & (nCount - 1)];
    Node_1401405B0** ppSlot = ppBucket;
    for (Node_1401405B0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_1401405B0(Iterator_1401405B0(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    Allocator_1401405B0* pAllocator = (Allocator_1401405B0*)sub_0000000140BB4BD0();
    AllocFn_1401405B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1401405B0* pNode = (Node_1401405B0*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if (sub_0000000140097DE0((Hash_1405BBDA0*)this))
        ppBucket = &ppBuckets[Hash_1401405B0(nKeyRef) & (nBucketCount - 1)];
    return InsertResult_1401405B0(Iterator_1401405B0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
