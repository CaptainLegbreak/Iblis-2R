// Copies a chained hash map: the parameters and bucket table first, then every node (a 16-byte aligned 0x50-byte
// element) pushed to the front of its bucket.
#include <new>
#include <xmmintrin.h>

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IntHashTable_14057F820;
void sub_000000014057F820(IntHashTable_14057F820* pMap, unsigned long long nRequested);   // 0x000000014057F820

struct alignas(16) Element_1406FDE10
{
    __m128 a[5];

    // read through a member: the source is then known to be 16-byte aligned (movaps loads)
    const Element_1406FDE10& Get() const { return *this; }
};

struct Node_1406FDE10
{
    Node_1406FDE10* pNext;                  // 0x00
    Element_1406FDE10 tElement;             // 0x10
};

struct Table_1406FDE10
{
    unsigned long long nBuckets;            // 0x00
    Node_1406FDE10** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x00000001406FDE10
void sub_00000001406FDE10(void* pUnused, Table_1406FDE10* pTo, const Table_1406FDE10* pFrom)
{
    pTo->nBuckets = pFrom->nBuckets;
    pTo->nSize = pFrom->nSize;
    pTo->ppBuckets = nullptr;
    pTo->fMaxLoadFactor = pFrom->fMaxLoadFactor;
    sub_000000014057F820((IntHashTable_14057F820*)pTo, pTo->nBuckets);
    if (!pFrom->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTo->nBuckets; ++i)
    {
        Node_1406FDE10** ppTo = pTo->ppBuckets;
        for (const Node_1406FDE10* p = pFrom->ppBuckets[i]; p; p = p->pNext)
        {
            DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
            Node_1406FDE10* pNode = static_cast<Node_1406FDE10*>(pfAlloc(pAllocator, sizeof(Node_1406FDE10), 16));
            pNode->pNext = ppTo[i];
            pNode->tElement = p->tElement.Get();
            ppTo[i] = pNode;
        }
    }
}
