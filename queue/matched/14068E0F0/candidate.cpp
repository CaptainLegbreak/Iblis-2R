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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UIntHashTable_140511000;
void sub_0000000140511000(UIntHashTable_140511000* pMap, unsigned long long nRequested);   // 0x0000000140511000

struct alignas(16) Element_14068E0F0
{
    __m128 a[5];

    // read through a member: the source is then known to be 16-byte aligned (movaps loads)
    const Element_14068E0F0& Get() const { return *this; }
};

struct Node_14068E0F0
{
    Node_14068E0F0* pNext;                  // 0x00
    Element_14068E0F0 tElement;             // 0x10
};

struct Table_14068E0F0
{
    unsigned long long nBuckets;            // 0x00
    Node_14068E0F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x000000014068E0F0
void sub_000000014068E0F0(void* pUnused, Table_14068E0F0* pTo, const Table_14068E0F0* pFrom)
{
    pTo->nBuckets = pFrom->nBuckets;
    pTo->nSize = pFrom->nSize;
    pTo->ppBuckets = nullptr;
    pTo->fMaxLoadFactor = pFrom->fMaxLoadFactor;
    sub_0000000140511000((UIntHashTable_140511000*)pTo, pTo->nBuckets);
    if (!pFrom->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTo->nBuckets; ++i)
    {
        Node_14068E0F0** ppTo = pTo->ppBuckets;
        for (const Node_14068E0F0* p = pFrom->ppBuckets[i]; p; p = p->pNext)
        {
            DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
            void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
            Node_14068E0F0* pNode = static_cast<Node_14068E0F0*>(pfAlloc(pAllocator, sizeof(Node_14068E0F0), 16));
            pNode->pNext = ppTo[i];
            pNode->tElement = p->tElement.Get();
            ppTo[i] = pNode;
        }
    }
}
