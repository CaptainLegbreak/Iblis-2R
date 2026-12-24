#include <new>
struct IAllocator_141457B40;
IAllocator_141457B40* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141457B40;
typedef void* (*AllocFn_141457B40)(AllocatorRaw_141457B40* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141457B40
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141457B40 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141457B40
{
    AllocatorVtbl_141457B40* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_141457B40
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

// A shared reference taken from another one: empty when that one's count is already zero.
struct Key_141457B40
{
    unsigned long long nObject;             // 0x00
    RefCount_141457B40* pRep;               // 0x08

    Key_141457B40(const Key_141457B40& tOther)
    {
        nObject = tOther.nObject;
        pRep = tOther.pRep;
        if (pRep && !Lock(pRep))
            nObject = 0;
    }
    static bool Lock(RefCount_141457B40* pRep)
    {
        for (long nCount = pRep->nUses; nCount; )
        {
            const long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Node_141457B40
{
    Node_141457B40* pNext;                  // 0x00
    Key_141457B40 tKey;                     // 0x08
};

struct Iterator_141457B40
{
    Iterator_141457B40(Node_141457B40* pN, Node_141457B40** ppB, Node_141457B40** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_141457B40* pNode;                  // 0x00
    Node_141457B40** ppBucket;              // 0x08
    Node_141457B40** ppEnd;                 // 0x10
};

struct InsertResult_141457B40
{
    InsertResult_141457B40(const Iterator_141457B40& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_141457B40 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_141457B40(const unsigned long long& nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Set_141457B40
{
    unsigned long long nBucketCount;        // 0x00
    Node_141457B40** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_141457B40 sub_0000000141457B40(const Key_141457B40& tKeyRef);
};

// Inserts the key into the set if it isn't there, allocating the buckets on first use and growing the table when it
// gets too full; returns where the key is and whether it was inserted.
// 0x0000000141457B40
InsertResult_141457B40 Set_141457B40::sub_0000000141457B40(const Key_141457B40& tKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    unsigned long long nKey = tKeyRef.nObject;
    unsigned long long nCount = nBucketCount;
    Node_141457B40** ppBucket = &ppBuckets[Hash_141457B40(nKey) & (nCount - 1)];
    Node_141457B40** ppSlot = ppBucket;
    for (Node_141457B40* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->tKey.nObject)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_141457B40(Iterator_141457B40(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    AllocatorRaw_141457B40* pAllocator = (AllocatorRaw_141457B40*)sub_0000000140B3AC60();
    AllocFn_141457B40 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141457B40* pNode = (Node_141457B40*)pfnAlloc(pAllocator, sizeof(Node_141457B40), 0x10);
    pNode->pNext = nullptr;
    new (&pNode->tKey) Key_141457B40(tKeyRef);
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_141457B40(tKeyRef.nObject) & (nBucketCount - 1)];
    }
    return InsertResult_141457B40(Iterator_141457B40(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
