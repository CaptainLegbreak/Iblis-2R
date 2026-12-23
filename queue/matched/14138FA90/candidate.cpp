struct Allocator_14138FA90;
typedef void* (*AllocFn_14138FA90)(Allocator_14138FA90* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14138FA90
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14138FA90 pfnAlloc;             // 0x08
};
struct Allocator_14138FA90
{
    AllocatorVtbl_14138FA90* pVtbl;         // 0x00
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

static inline unsigned long long Hash_14138FA90(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Owner_14138FA90;

// The callable that is told about each change.
struct Callable_14138FA90
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(bool* pArg, Owner_14138FA90* pOwner);
};

// A tagged small-buffer slot: the callable is inline, or on the heap when bit 0 is set.
union Tagged_14138FA90
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Owner_14138FA90
{
    char pad00[0x30];
    UIntHashTable_14008B260 tSet;           // 0x30
    char pad50[0xC8 - 0x50];
    Tagged_14138FA90* pCallback;            // 0xC8
};

// The event that names the id to add.
struct Event_14138FA90
{
    int nType;                              // 0x00
    unsigned int nId;                       // 0x04
};

// Adds the event's id to the owner's set, then calls the owner's callback. The callback's flag is written into the
// fourth parameter's slot, which the caller does not use otherwise.
// 0x000000014138FA90
void sub_000000014138FA90(void* p1, void* p2, void* p3, int nArg, void* p5, const Event_14138FA90* pEvent, void* p7, Owner_14138FA90* pOwner)
{
    unsigned int nKey = pEvent->nId;
    UIntHashTable_14008B260* pSet = &pOwner->tSet;
    if (!pSet->ppBuckets)
        sub_0000000140097280(pSet, pSet->nBucketCount);
    UIntHashNode_14008B260** ppSlot = &pSet->ppBuckets[Hash_14138FA90(nKey) & (pSet->nBucketCount - 1)];
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (!*ppSlot)
    {
        Allocator_14138FA90* pAllocator = (Allocator_14138FA90*)sub_0000000140BB4BD0();
        AllocFn_14138FA90 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        UIntHashNode_14008B260* pNode = (UIntHashNode_14008B260*)pfnAlloc(pAllocator, 0x10, 0x10);
        pNode->pNext = nullptr;
        pNode->nKey = nKey;
        *ppSlot = pNode;
        ++pSet->nSize;
        sub_0000000140097D60((UIntHashTable_14008B260*)((Hash_1405BBDA0*)pSet));
    }
    Tagged_14138FA90* pTagged = pOwner->pCallback;
    *(bool*)&nArg = false;
    Callable_14138FA90* pCallable = pTagged->bHeap ? (Callable_14138FA90*)(pTagged->nValue & ~1ull) : (Callable_14138FA90*)pTagged;
    pCallable->Invoke((bool*)&nArg, pOwner);
}
