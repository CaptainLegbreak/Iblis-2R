#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1411ECD80;
typedef void* (*AllocFn_1411ECD80)(Allocator_1411ECD80* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1411ECD80
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1411ECD80 pfnAlloc;             // 0x08
};
struct Allocator_1411ECD80
{
    AllocatorVtbl_1411ECD80* pVtbl;         // 0x00
};

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Value_1411ECD80
{
    Value_1411ECD80() { pData = aBuffer; nSize = 0; nCapacity = 15; bInline = 1; *pData = 0; n28 = 0; n30 = 0; }
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;           // 0x10, top bit: the text is in aBuffer
    unsigned long long bInline : 1;
    char aBuffer[0x10];                     // 0x18
    unsigned long long n28;                 // 0x28
    int n30;                                // 0x30
};
struct Node_1411ECD80
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Value_1411ECD80 tValue;                 // 0x10
};
struct Map_1411ECD80 : UIntHashTable_14007C1C0
{
    Value_1411ECD80& sub_00000001411ECD80(const unsigned int& nKey);
};

void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30
bool sub_0000000140087710(UIntHashTable_14007C1C0* pTable);   // 0x0000000140087710

inline Node_1411ECD80* TryEmplace_1411ECD80(Map_1411ECD80* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140086C30(pMap, pMap->nBucketCount);
    unsigned int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14007C1C0** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_1411ECD80* pAllocator = (Allocator_1411ECD80*)sub_0000000140B3AC60();
        AllocFn_1411ECD80 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_1411ECD80* pNode = (Node_1411ECD80*)pfnAlloc(pAllocator, sizeof(Node_1411ECD80), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        new (&pNode->tValue) Value_1411ECD80();
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        sub_0000000140087710(pMap);
        return pNode;
    }
    return (Node_1411ECD80*)pFound;
}

// Returns the value for the key, adding an empty one at the front of its bucket when the key is new.
// 0x00000001411ECD80
Value_1411ECD80& Map_1411ECD80::sub_00000001411ECD80(const unsigned int& nKeyRef)
{
    return TryEmplace_1411ECD80(this, nKeyRef)->tValue;
}
