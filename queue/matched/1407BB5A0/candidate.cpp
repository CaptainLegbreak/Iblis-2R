#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Shared_1407BB5A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUses;                              // 0x08
    volatile long nRefs;                    // 0x0C
};
struct Node_1407BB5A0
{
    Node_1407BB5A0* pNext;                  // 0x00
    char _unk0x08[0x10];                    // 0x08
    Shared_1407BB5A0* pValue;               // 0x18
};
struct Table_1407BB5A0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407BB5A0** pBuckets;              // 0x08
};

// Frees every node of the bucket table, dropping each node's reference, then the bucket array.
// 0x00000001407BB5A0
void sub_00000001407BB5A0(Table_1407BB5A0* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned long long i = 0; i < pTable->nBucketCount; ++i)
        {
            Node_1407BB5A0* pNode = pTable->pBuckets[i];
            while (pNode)
            {
                Node_1407BB5A0* pNext = pNode->pNext;
                Shared_1407BB5A0* pValue = pNode->pValue;
                if (pValue && _InterlockedExchangeAdd(&pValue->nRefs, -1) == 1)
                    pValue->Destroy();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        auto* pBuckets = pTable->pBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pTable->pBuckets = nullptr;
    }
}
