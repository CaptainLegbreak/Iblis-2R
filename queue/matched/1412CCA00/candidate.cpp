struct IAllocator_1412CCA00;
IAllocator_1412CCA00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1412CCA00;
typedef void* (*AllocFn_1412CCA00)(AllocatorRaw_1412CCA00* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1412CCA00
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1412CCA00 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1412CCA00
{
    AllocatorVtbl_1412CCA00* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330
struct Hash_14050FFD0;
bool sub_000000014050FFD0(Hash_14050FFD0* pHash);   // 0x000000014050FFD0

struct Object_1412C7030
{
    Object_1412C7030();   // 0x00000001412C7030
    char aData[0x128];
};

struct Node_1412CCA00
{
    Node_1412CCA00* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_1412C7030 tValue;                // 0x10
};

static inline unsigned long long Hash_1412CCA00(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1412CCA00
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412CCA00** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Object_1412C7030* sub_00000001412CCA00(const unsigned long long& nKeyRef);
};

// Returns the value for the key, adding a default-constructed one at the front of its bucket if the key is new.
// 0x00000001412CCA00
Object_1412C7030* Map_1412CCA00::sub_00000001412CCA00(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_1412CCA00** ppBucket = &ppBuckets[Hash_1412CCA00(nKeyRef) & (nBucketCount - 1)];
    Node_1412CCA00** ppSlot = ppBucket;
    for (Node_1412CCA00* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1412CCA00* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1412CCA00* pAllocator = (AllocatorRaw_1412CCA00*)sub_0000000140B3AC60();
        AllocFn_1412CCA00 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1412CCA00*)pfnAlloc(pAllocator, sizeof(Node_1412CCA00), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.Object_1412C7030::Object_1412C7030();
        *ppBucket = pNode;
        ++nSize;
        sub_000000014050FFD0((Hash_14050FFD0*)this);
    }
    return &pNode->tValue;
}
