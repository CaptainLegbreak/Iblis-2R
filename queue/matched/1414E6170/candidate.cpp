#include <new>
struct IAllocator_1414E6170;
IAllocator_1414E6170* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1414E6170;
typedef void* (*AllocFn_1414E6170)(AllocatorRaw_1414E6170* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1414E6170
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1414E6170 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1414E6170
{
    AllocatorVtbl_1414E6170* pVtbl;         // 0x00
};

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pObject, unsigned long long nValue);   // 0x00000001400F9220

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1414E6170
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

// A shared reference taken from another one: empty when that one's count is already zero.
struct Key_1414E6170
{
    unsigned long long nObject;             // 0x00
    RefCount_1414E6170* pRep;               // 0x08

    Key_1414E6170(const Key_1414E6170& tOther)
    {
        nObject = tOther.nObject;
        pRep = tOther.pRep;
        if (pRep && !Lock(pRep))
            nObject = 0;
    }
    static bool Lock(RefCount_1414E6170* pRep)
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

struct Node_1414E6170
{
    Node_1414E6170* pNext;                  // 0x00
    Key_1414E6170 tKey;                     // 0x08
};

struct Iterator_1414E6170
{
    Iterator_1414E6170(Node_1414E6170* pN, Node_1414E6170** ppB, Node_1414E6170** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_1414E6170* pNode;                  // 0x00
    Node_1414E6170** ppBucket;              // 0x08
    Node_1414E6170** ppEnd;                 // 0x10
};

struct InsertResult_1414E6170
{
    InsertResult_1414E6170(const Iterator_1414E6170& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1414E6170 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_1414E6170(const unsigned long long& nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Set_1414E6170
{
    unsigned long long nBucketCount;        // 0x00
    Node_1414E6170** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_1414E6170 sub_00000001414E6170(const Key_1414E6170& tKeyRef);
};

// Inserts the key into the set if it isn't there, allocating the buckets on first use and growing the table when it
// gets too full; returns where the key is and whether it was inserted.
// 0x00000001414E6170
InsertResult_1414E6170 Set_1414E6170::sub_00000001414E6170(const Key_1414E6170& tKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount);
    unsigned long long nKey = tKeyRef.nObject;
    unsigned long long nCount = nBucketCount;
    Node_1414E6170** ppBucket = &ppBuckets[Hash_1414E6170(nKey) & (nCount - 1)];
    Node_1414E6170** ppSlot = ppBucket;
    for (Node_1414E6170* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->tKey.nObject)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_1414E6170(Iterator_1414E6170(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    AllocatorRaw_1414E6170* pAllocator = (AllocatorRaw_1414E6170*)sub_0000000140BB4BD0();
    AllocFn_1414E6170 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1414E6170* pNode = (Node_1414E6170*)pfnAlloc(pAllocator, sizeof(Node_1414E6170), 0x10);
    pNode->pNext = nullptr;
    new (&pNode->tKey) Key_1414E6170(tKeyRef);
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1414E6170(tKeyRef.nObject) & (nBucketCount - 1)];
    }
    return InsertResult_1414E6170(Iterator_1414E6170(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
