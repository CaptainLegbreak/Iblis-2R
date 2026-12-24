// Source by chat 2r-whbo (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Resets a registry: resets its embedded handler, hands its key back to the owner, clears two fields and empties its
// hash table, releasing every node's shared reference and freeing the nodes.
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1412ACFE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_1412ACFE0
{
    void* pObject;
    RefCount_1412ACFE0* pRep;

    __forceinline ~SharedPtr_1412ACFE0()
    {
        RefCount_1412ACFE0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Node_1412ACFE0
{
    Node_1412ACFE0* pNext;                  // 0x00
    char pad08[0x08];
    SharedPtr_1412ACFE0 tValue;             // 0x10
};

struct Buckets_1412ACFE0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412ACFE0** ppBuckets;             // 0x08
    unsigned long long nNodes;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_1412ACFE0* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1412ACFE0* pNext = pNode->pNext;
                    pNode->tValue.~SharedPtr_1412ACFE0();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nNodes = 0;
    }
};

struct Handler_1412ACFE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

struct Owner_1412ACFE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Release(void* pKey);
};

struct Registry_1412ACFE0
{
    char pad00[0x18];
    Owner_1412ACFE0* pOwner;                // 0x18
    char pad20[0x08];
    Handler_1412ACFE0 tHandler;             // 0x28
    char pad30[0x28];
    bool bActive;                           // 0x58
    char pad59[0x07];
    void* pKey;                             // 0x60
    char pad68[0x08];
    void* pPending;                         // 0x70
    char pad78[0x08];
    Buckets_1412ACFE0 tTable;               // 0x80

    void sub_00000001412ACFE0();
};

// 0x00000001412ACFE0
void Registry_1412ACFE0::sub_00000001412ACFE0()
{
    tHandler.Reset();
    pOwner->Release(pKey);
    bActive = false;
    pPending = nullptr;
    tTable.Clear();
}
