struct IAllocator_1400F9010
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1400F9010* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1400F9010;
typedef void* (*AllocFn_1400F9010)(AllocatorRaw_1400F9010* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1400F9010
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1400F9010 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1400F9010
{
    AllocatorVtbl_1400F9010* pVtbl;         // 0x00
};

struct Object_1400F8AF0;
void sub_00000001400F8AF0(Object_1400F8AF0** ppObject);   // 0x00000001400F8AF0

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

static inline Object_1400F8AF0* Release_1400F9010(Object_1400F8AF0*& pRef)
{
    Object_1400F8AF0* p = pRef;
    pRef = nullptr;
    return p;
}

struct Node_1400F9010
{
    Node_1400F9010(const unsigned long long& nKeyRef, Object_1400F8AF0*&& pValueRef) : pNext(nullptr), nKey(nKeyRef), pValue(Release_1400F9010(pValueRef)) {}
    Node_1400F9010* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_1400F8AF0* pValue;               // 0x10
};

struct Iterator_1400F9010
{
    Iterator_1400F9010(Node_1400F9010* p, Node_1400F9010** pb, Node_1400F9010** pe) : pNode(p), ppBucket(pb), ppEnd(pe) {}
    Node_1400F9010* pNode;                  // 0x00
    Node_1400F9010** ppBucket;              // 0x08
    Node_1400F9010** ppEnd;                 // 0x10
};

struct InsertResult_1400F9010
{
    InsertResult_1400F9010(const Iterator_1400F9010& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1400F9010 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_1400F9010(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1400F9010
{
    unsigned long long nBucketCount;        // 0x00
    Node_1400F9010** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_1400F9010 sub_00000001400F9010(const unsigned long long& nKeyRef, Object_1400F8AF0*&& pValueRef);
};

// Builds a node for the key that takes over the value, then links it into the map unless the key is already there; a
// duplicate node is torn down and freed. Grows the table when it gets too full.
// 0x00000001400F9010
InsertResult_1400F9010 Map_1400F9010::sub_00000001400F9010(const unsigned long long& nKeyRef, Object_1400F8AF0*&& pValueRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    AllocatorRaw_1400F9010* pAllocator = (AllocatorRaw_1400F9010*)sub_0000000140BB4BD0();
    AllocFn_1400F9010 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1400F9010* pNode = (Node_1400F9010*)pfnAlloc(pAllocator, sizeof(Node_1400F9010), 16);
    pNode->Node_1400F9010::Node_1400F9010(nKeyRef, static_cast<Object_1400F8AF0*&&>(pValueRef));
    unsigned long long nKey = pNode->nKey;
    Node_1400F9010** ppBucket = &ppBuckets[Hash_1400F9010(nKey) & (nBucketCount - 1)];
    Node_1400F9010** ppSlot = ppBucket;
    for (Node_1400F9010* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKey == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1400F9010* pFound = *ppSlot;
    if (pFound)
    {
        sub_00000001400F8AF0(&pNode->pValue);
        sub_0000000140BB4BD0()->Free(pNode);
        return InsertResult_1400F9010(Iterator_1400F9010(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = nullptr;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1400F9010(pNode->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1400F9010(Iterator_1400F9010(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
