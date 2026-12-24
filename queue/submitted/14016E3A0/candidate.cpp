struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_14016E3A0;
typedef void* (*AllocFn_14016E3A0)(Allocator_14016E3A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14016E3A0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14016E3A0 pfnAlloc;             // 0x08
};
struct Allocator_14016E3A0
{
    AllocatorVtbl_14016E3A0* pVtbl;         // 0x00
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
struct Hash_1405BBDA0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280
bool sub_0000000140097D60(UIntHashTable_14008B260* pHash);   // 0x0000000140097D60

static inline unsigned long long Hash_14016E3A0(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Iterator_14016E3A0
{
    UIntHashNode_14008B260* pNode;
    UIntHashNode_14008B260** ppBucket;
    UIntHashNode_14008B260** ppEnd;
    Iterator_14016E3A0(UIntHashNode_14008B260* p, UIntHashNode_14008B260** a, UIntHashNode_14008B260** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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

struct HashSet_14016E3A0 : UIntHashTable_14008B260
{
    Iterator_14016E3A0 End() const
    {
        UIntHashNode_14008B260** ppEnd = ppBuckets + nBucketCount;
        return Iterator_14016E3A0(nullptr, ppEnd, ppEnd);
    }
    __forceinline void Insert(Iterator_14016E3A0 it, Iterator_14016E3A0 e)
    {
        for (; it.pNode != e.pNode; it.Next())
            Insert(it.pNode->nKey);
    }
    Iterator_14016E3A0 Begin() const
    {
        UIntHashNode_14008B260** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_14016E3A0 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return Iterator_14016E3A0(nullptr, ppEnd, ppEnd);
    }
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                UIntHashNode_14008B260* pNode = ppBuckets[i];
                while (pNode)
                {
                    UIntHashNode_14008B260* pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    void Insert(const unsigned int& nKey)
    {
        const unsigned long long nHash = Hash_14016E3A0(nKey);
        if (!ppBuckets)
            sub_0000000140097280(this, nBucketCount);
        UIntHashNode_14008B260** ppSlot = &ppBuckets[(nBucketCount - 1) & nHash];
        for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (!*ppSlot)
        {
            Allocator_14016E3A0* pAllocator = (Allocator_14016E3A0*)sub_0000000140BB4BD0();
            AllocFn_14016E3A0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            UIntHashNode_14008B260* pNode = (UIntHashNode_14008B260*)pfnAlloc(pAllocator, 0x10, 0x10);
            pNode->pNext = nullptr;
            pNode->nKey = nKey;
            *ppSlot = pNode;
            ++nSize;
            sub_0000000140097D60((UIntHashTable_14008B260*)((Hash_1405BBDA0*)this));
        }
    }
    HashSet_14016E3A0& sub_000000014016E3A0(const HashSet_14016E3A0& other);
};

// Copies another set of unsigned keys into this one: frees every node, then inserts each of the other set's keys.
// 0x000000014016E3A0
HashSet_14016E3A0& HashSet_14016E3A0::sub_000000014016E3A0(const HashSet_14016E3A0& other)
{
    if (this != &other)
    {
        Clear();
        Insert(other.Begin(), other.End());
    }
    return *this;
}
