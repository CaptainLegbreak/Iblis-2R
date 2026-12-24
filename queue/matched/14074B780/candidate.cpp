#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Shared_14074B780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUses;                              // 0x08
    volatile long nRefs;                    // 0x0C
};
struct Node_14074B780
{
    Node_14074B780* pNext;                  // 0x00
    char _unk0x08[0x10];                    // 0x08
    Shared_14074B780* pValue;               // 0x18
};
struct Table_14074B780
{
    unsigned long long nBucketCount;        // 0x00
    Node_14074B780** pBuckets;              // 0x08
};

// Frees every node of the bucket table, dropping each node's reference, then the bucket array.
// 0x000000014074B780
void sub_000000014074B780(Table_14074B780* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned long long i = 0; i < pTable->nBucketCount; ++i)
        {
            Node_14074B780* pNode = pTable->pBuckets[i];
            while (pNode)
            {
                Node_14074B780* pNext = pNode->pNext;
                Shared_14074B780* pValue = pNode->pValue;
                if (pValue && _InterlockedExchangeAdd(&pValue->nRefs, -1) == 1)
                    pValue->Destroy();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        auto* pBuckets = pTable->pBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pTable->pBuckets = nullptr;
    }
}
