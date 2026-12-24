struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_140140140;
typedef void* (*AllocFn_140140140)(Allocator_140140140* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140140140
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140140140 pfnAlloc;             // 0x08
};
struct Allocator_140140140
{
    AllocatorVtbl_140140140* pVtbl;         // 0x00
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
struct Hash_14054D2D0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30
bool sub_0000000140087710(UIntHashTable_14007C1C0* pHash);   // 0x0000000140087710

static inline unsigned long long Hash_140140140(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Iterator_140140140
{
    UIntHashNode_14007C1C0* pNode;
    UIntHashNode_14007C1C0** ppBucket;
    UIntHashNode_14007C1C0** ppEnd;
    Iterator_140140140(UIntHashNode_14007C1C0* p, UIntHashNode_14007C1C0** a, UIntHashNode_14007C1C0** b) : pNode(p), ppBucket(a), ppEnd(b) {}
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct HashSet_140140140 : UIntHashTable_14007C1C0
{
    Iterator_140140140 End() const
    {
        UIntHashNode_14007C1C0** ppEnd = ppBuckets + nBucketCount;
        return Iterator_140140140(nullptr, ppEnd, ppEnd);
    }
    __forceinline void Insert(Iterator_140140140 it, Iterator_140140140 e)
    {
        for (; it.pNode != e.pNode; it.Next())
            Insert(it.pNode->nKey);
    }
    Iterator_140140140 Begin() const
    {
        UIntHashNode_14007C1C0** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_140140140 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return Iterator_140140140(nullptr, ppEnd, ppEnd);
    }
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                UIntHashNode_14007C1C0* pNode = ppBuckets[i];
                while (pNode)
                {
                    UIntHashNode_14007C1C0* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    void Insert(const unsigned int& nKey)
    {
        const unsigned long long nHash = Hash_140140140(nKey);
        if (!ppBuckets)
            sub_0000000140086C30(this, nBucketCount);
        UIntHashNode_14007C1C0** ppSlot = &ppBuckets[(nBucketCount - 1) & nHash];
        for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (!*ppSlot)
        {
            Allocator_140140140* pAllocator = (Allocator_140140140*)sub_0000000140B3AC60();
            AllocFn_140140140 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            UIntHashNode_14007C1C0* pNode = (UIntHashNode_14007C1C0*)pfnAlloc(pAllocator, 0x10, 0x10);
            pNode->pNext = nullptr;
            pNode->nKey = nKey;
            *ppSlot = pNode;
            ++nSize;
            sub_0000000140087710((UIntHashTable_14007C1C0*)((Hash_14054D2D0*)this));
        }
    }
    HashSet_140140140& sub_0000000140140140(const HashSet_140140140& other);
};

// Copies another set of unsigned keys into this one: frees every node, then inserts each of the other set's keys.
// 0x0000000140140140
HashSet_140140140& HashSet_140140140::sub_0000000140140140(const HashSet_140140140& other)
{
    if (this != &other)
    {
        Clear();
        Insert(other.Begin(), other.End());
    }
    return *this;
}
