struct IAllocator_14007BD30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14007BD30* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_14007BD30;
typedef void* (*AllocFn_14007BD30)(AllocatorRaw_14007BD30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14007BD30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14007BD30 pfnAlloc;             // 0x08
};
struct AllocatorRaw_14007BD30
{
    AllocatorVtbl_14007BD30* pVtbl;         // 0x00
};

struct IPayload_14007BD30
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct UIntHashTable_14007C1C0;
void sub_000000014007C1C0(UIntHashTable_14007C1C0* pMap, unsigned long long nRequested);   // 0x000000014007C1C0

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_14007BD30
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    Slot_14007BD30() { nValue = 1; }
    IPayload_14007BD30* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007BD30*)(nValue & ~1ull) : (IPayload_14007BD30*)this;
    }
};

struct Value_14007BD30
{
    Slot_14007BD30 tSlot;                   // 0x00
    int nState = 0;                         // 0x28
    bool bFlag = false;                     // 0x2c
};

// The key and its value, built together.
struct Pair_14007BD30
{
    Pair_14007BD30(const unsigned int& nKeyRef) : nKey(nKeyRef), tValue() {}
    unsigned int nKey;                      // 0x00
    Value_14007BD30 tValue;                 // 0x08
};
struct Node_14007BD30
{
    Node_14007BD30* pNext;                  // 0x00
    Pair_14007BD30 tPair;                   // 0x08

    Node_14007BD30(const unsigned int& nKeyRef) : pNext(nullptr), tPair(nKeyRef) {}
};

struct Iterator_14007BD30
{
    Iterator_14007BD30(Node_14007BD30* p, Node_14007BD30** pb, Node_14007BD30** pe) : pNode(p), ppBucket(pb), ppEnd(pe) {}
    Node_14007BD30* pNode;                  // 0x00
    Node_14007BD30** ppBucket;              // 0x08
    Node_14007BD30** ppEnd;                 // 0x10
};

struct InsertResult_14007BD30
{
    InsertResult_14007BD30(const Iterator_14007BD30& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14007BD30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct EmplaceTag_14007BD30 {};

static inline unsigned long long Hash_14007BD30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_14007BD30
{
    unsigned long long nBucketCount;        // 0x00
    Node_14007BD30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14007BD30 sub_000000014007BD30(EmplaceTag_14007BD30 tTag, const unsigned int& nKeyRef);
};

// Builds a node for the key with an empty value, then links it into the map unless the key is already there; a
// duplicate node is torn down and freed. Grows the table when it gets too full.
// 0x000000014007BD30
InsertResult_14007BD30 Map_14007BD30::sub_000000014007BD30(EmplaceTag_14007BD30 tTag, const unsigned int& nKeyRef)
{
    if (!ppBuckets)
        sub_000000014007C1C0((UIntHashTable_14007C1C0*)this, nBucketCount);
    AllocatorRaw_14007BD30* pAllocator = (AllocatorRaw_14007BD30*)sub_0000000140B3AC60();
    AllocFn_14007BD30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14007BD30* pNode = (Node_14007BD30*)pfnAlloc(pAllocator, sizeof(Node_14007BD30), 16);
    pNode->Node_14007BD30::Node_14007BD30(nKeyRef);
    unsigned int nKey = pNode->tPair.nKey;
    Node_14007BD30** ppBucket = &ppBuckets[Hash_14007BD30(nKey) & (nBucketCount - 1)];
    Node_14007BD30** ppSlot = ppBucket;
    for (Node_14007BD30* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKey == pCur->tPair.nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_14007BD30* pFound = *ppSlot;
    if (pFound)
    {
        IPayload_14007BD30* pPayload = pNode->tPair.tValue.tSlot.Get();
        if (pPayload)
        {
            pPayload->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&pNode->tPair.tValue.tSlot);
        }
        sub_0000000140B3AC60()->Free(pNode);
        return InsertResult_14007BD30(Iterator_14007BD30(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = nullptr;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_000000014007C1C0((UIntHashTable_14007C1C0*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_14007BD30(pNode->tPair.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14007BD30(Iterator_14007BD30(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
