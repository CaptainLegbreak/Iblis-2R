#include <xmmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct UIntHashNode_14057FA10;
struct UIntHashTable_14057FA10;
void sub_000000014057FA10(UIntHashTable_14057FA10* pMap, unsigned long long nRequested);   // 0x000000014057FA10

// A node's payload: five 16-byte rows.
struct Value_1406FDD20
{
    __m128 v00;                 // 0x00
    __m128 v10;                 // 0x10
    __m128 v20;                 // 0x20
    __m128 v30;                 // 0x30
    __m128 v40;                 // 0x40
};

struct Node_1406FDD20
{
    Node_1406FDD20* pNext;      // 0x00
    Value_1406FDD20 tValue;     // 0x10
};

struct Table_1406FDD20
{
    unsigned long long nBucketCount;    // 0x00
    Node_1406FDD20** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

// Copy-constructs the table from another: same sizes, its own buckets, each chain copied node by node.
// 0x00000001406FDD20
void sub_00000001406FDD20(void* pUnused, Table_1406FDD20* pThis, const Table_1406FDD20* pOther)
{
    unsigned long long nBucketCount = pOther->nBucketCount;
    pThis->nBucketCount = nBucketCount;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_000000014057FA10((UIntHashTable_14057FA10*)pThis, nBucketCount);
    if (!pOther->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1406FDD20** ppBuckets = pThis->ppBuckets;
        for (Node_1406FDD20* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            Node_1406FDD20* pCopy = static_cast<Node_1406FDD20*>(pfAlloc(pAllocator, 0x60, 0x10));
            pCopy->pNext = ppBuckets[i];
            pCopy->tValue = pNode->tValue;
            ppBuckets[i] = pCopy;
        }
    }
}
