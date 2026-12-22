struct IAllocator_141357F60;
IAllocator_141357F60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141357F60;
typedef void* (*AllocFn_141357F60)(AllocatorRaw_141357F60* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141357F60
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141357F60 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141357F60
{
    AllocatorVtbl_141357F60* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220
struct Hash_14057E9E0;
bool sub_000000014057E9E0(Hash_14057E9E0* pHash);   // 0x000000014057E9E0

struct Object_1413526D0
{
    Object_1413526D0();   // 0x00000001413526D0
    char aData[0x128];
};

struct Node_141357F60
{
    Node_141357F60* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_1413526D0 tValue;                // 0x10
};

static inline unsigned long long Hash_141357F60(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_141357F60
{
    unsigned long long nBucketCount;        // 0x00
    Node_141357F60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Object_1413526D0* sub_0000000141357F60(const unsigned long long& nKeyRef);
};

// Returns the value for the key, adding a default-constructed one at the front of its bucket if the key is new.
// 0x0000000141357F60
Object_1413526D0* Map_141357F60::sub_0000000141357F60(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    Node_141357F60** ppBucket = &ppBuckets[Hash_141357F60(nKeyRef) & (nBucketCount - 1)];
    Node_141357F60** ppSlot = ppBucket;
    for (Node_141357F60* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_141357F60* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_141357F60* pAllocator = (AllocatorRaw_141357F60*)sub_0000000140BB4BD0();
        AllocFn_141357F60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_141357F60*)pfnAlloc(pAllocator, sizeof(Node_141357F60), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.Object_1413526D0::Object_1413526D0();
        *ppBucket = pNode;
        ++nSize;
        sub_000000014057E9E0((Hash_14057E9E0*)this);
    }
    return &pNode->tValue;
}
