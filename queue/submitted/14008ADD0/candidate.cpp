struct IAllocator_14008ADD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14008ADD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_14008ADD0;
typedef void* (*AllocFn_14008ADD0)(AllocatorRaw_14008ADD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14008ADD0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14008ADD0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_14008ADD0
{
    AllocatorVtbl_14008ADD0* pVtbl;         // 0x00
};

struct IPayload_14008ADD0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct UIntHashTable_14008B260;
void sub_000000014008B260(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x000000014008B260

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_14008ADD0
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    Slot_14008ADD0() { nValue = 1; }
    IPayload_14008ADD0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008ADD0*)(nValue & ~1ull) : (IPayload_14008ADD0*)this;
    }
};

struct Value_14008ADD0
{
    Slot_14008ADD0 tSlot;                   // 0x00
    int nState = 0;                         // 0x28
    bool bFlag = false;                     // 0x2c
};

// The key and its value, built together.
struct Pair_14008ADD0
{
    Pair_14008ADD0(const unsigned int& nKeyRef) : nKey(nKeyRef), tValue() {}
    unsigned int nKey;                      // 0x00
    Value_14008ADD0 tValue;                 // 0x08
};
struct Node_14008ADD0
{
    Node_14008ADD0* pNext;                  // 0x00
    Pair_14008ADD0 tPair;                   // 0x08

    Node_14008ADD0(const unsigned int& nKeyRef) : pNext(nullptr), tPair(nKeyRef) {}
};

struct Iterator_14008ADD0
{
    Iterator_14008ADD0(Node_14008ADD0* p, Node_14008ADD0** pb, Node_14008ADD0** pe) : pNode(p), ppBucket(pb), ppEnd(pe) {}
    Node_14008ADD0* pNode;                  // 0x00
    Node_14008ADD0** ppBucket;              // 0x08
    Node_14008ADD0** ppEnd;                 // 0x10
};

struct InsertResult_14008ADD0
{
    InsertResult_14008ADD0(const Iterator_14008ADD0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14008ADD0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct EmplaceTag_14008ADD0 {};

static inline unsigned long long Hash_14008ADD0(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_14008ADD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14008ADD0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14008ADD0 sub_000000014008ADD0(EmplaceTag_14008ADD0 tTag, const unsigned int& nKeyRef);
};

// Builds a node for the key with an empty value, then links it into the map unless the key is already there; a
// duplicate node is torn down and freed. Grows the table when it gets too full.
// 0x000000014008ADD0
InsertResult_14008ADD0 Map_14008ADD0::sub_000000014008ADD0(EmplaceTag_14008ADD0 tTag, const unsigned int& nKeyRef)
{
    if (!ppBuckets)
        sub_000000014008B260((UIntHashTable_14008B260*)this, nBucketCount);
    AllocatorRaw_14008ADD0* pAllocator = (AllocatorRaw_14008ADD0*)sub_0000000140BB4BD0();
    AllocFn_14008ADD0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14008ADD0* pNode = (Node_14008ADD0*)pfnAlloc(pAllocator, sizeof(Node_14008ADD0), 16);
    pNode->Node_14008ADD0::Node_14008ADD0(nKeyRef);
    unsigned int nKey = pNode->tPair.nKey;
    Node_14008ADD0** ppBucket = &ppBuckets[Hash_14008ADD0(nKey) & (nBucketCount - 1)];
    Node_14008ADD0** ppSlot = ppBucket;
    for (Node_14008ADD0* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKey == pCur->tPair.nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_14008ADD0* pFound = *ppSlot;
    if (pFound)
    {
        IPayload_14008ADD0* pPayload = pNode->tPair.tValue.tSlot.Get();
        if (pPayload)
        {
            pPayload->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&pNode->tPair.tValue.tSlot);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        return InsertResult_14008ADD0(Iterator_14008ADD0(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = nullptr;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_000000014008B260((UIntHashTable_14008B260*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_14008ADD0(pNode->tPair.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14008ADD0(Iterator_14008ADD0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
