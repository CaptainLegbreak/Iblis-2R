#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_141271720;
typedef void* (*AllocFn_141271720)(Allocator_141271720* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141271720
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141271720 pfnAlloc;             // 0x08
};
struct Allocator_141271720
{
    AllocatorVtbl_141271720* pVtbl;         // 0x00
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
struct Value_141271720
{
    Value_141271720() { pData = aBuffer; nSize = 0; nCapacity = 15; bInline = 1; *pData = 0; n28 = 0; n30 = 0; }
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;           // 0x10, top bit: the text is in aBuffer
    unsigned long long bInline : 1;
    char aBuffer[0x10];                     // 0x18
    unsigned long long n28;                 // 0x28
    int n30;                                // 0x30
};
struct Node_141271720
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Value_141271720 tValue;                 // 0x10
};
struct Map_141271720 : UIntHashTable_14008B260
{
    Value_141271720& sub_0000000141271720(const unsigned int& nKey);
};

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280
bool sub_00000001411596D0(UIntHashTable_14008B260* pTable);   // 0x00000001411596D0

inline Node_141271720* TryEmplace_141271720(Map_141271720* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140097280(pMap, pMap->nBucketCount);
    unsigned int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14008B260** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_141271720* pAllocator = (Allocator_141271720*)sub_0000000140BB4BD0();
        AllocFn_141271720 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_141271720* pNode = (Node_141271720*)pfnAlloc(pAllocator, sizeof(Node_141271720), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        new (&pNode->tValue) Value_141271720();
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        sub_00000001411596D0(pMap);
        return pNode;
    }
    return (Node_141271720*)pFound;
}

// Returns the value for the key, adding an empty one at the front of its bucket when the key is new.
// 0x0000000141271720
Value_141271720& Map_141271720::sub_0000000141271720(const unsigned int& nKeyRef)
{
    return TryEmplace_141271720(this, nKeyRef)->tValue;
}
