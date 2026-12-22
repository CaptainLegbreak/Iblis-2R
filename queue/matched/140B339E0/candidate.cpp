#include <intrin.h>
#include <new>
#include <utility>

struct Allocator_140B33B50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Shared_140B339E0
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;   // 0x08
};

// A counted reference: moving it leaves the source empty, dropping it releases the object.
struct Ref_140B339E0
{
    Shared_140B339E0* p;

    Ref_140B339E0(Ref_140B339E0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
    ~Ref_140B339E0()
    {
        Shared_140B339E0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
            pShared->Destroy();
    }
};

struct Key_140B339E0
{
    unsigned int nHash;
    unsigned int nUnk04;
    void* pUnk08;
};

struct Entry_140B339E0
{
    Key_140B339E0 tKey;                     // 0x00
    Ref_140B339E0 tShared;                  // 0x10

    Entry_140B339E0(Entry_140B339E0&& tOther) = default;
};

struct HashIndex_140B33B50
{
    unsigned int* pBuckets;                 // 0x00 (first entry per bucket, -1 when empty)
    Entry_140B339E0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10 (next entry in the same bucket)
    Allocator_140B33B50* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nEntries;                  // 0x24
    unsigned int nCapacity;                 // 0x28

    Entry_140B339E0* sub_0000000140B339E0(unsigned int nSlot);
};

void sub_0000000140B33B50(HashIndex_140B33B50* pThis, unsigned int nBuckets);   // 0x0000000140B33B50

// Adds an entry at the head of the bucket's chain, doubling the entry and chain arrays (at least 8) when they are
// full, and returns it.
// 0x0000000140B339E0
Entry_140B339E0* HashIndex_140B33B50::sub_0000000140B339E0(unsigned int nSlot)
{
    unsigned int nIndex = nEntries;
    unsigned int* pChain;
    if (nIndex == nCapacity)
    {
        unsigned int nNewCapacity = nCapacity * 2;
        if (!pBuckets)
            sub_0000000140B33B50(this, nBuckets);
        if (nNewCapacity < 8)
            nNewCapacity = 8;
        Entry_140B339E0* pNewEntries = static_cast<Entry_140B339E0*>(pAllocator->Allocate(nNewCapacity * sizeof(Entry_140B339E0), 16));
        pChain = static_cast<unsigned int*>(pAllocator->Allocate(nNewCapacity * sizeof(unsigned int), 16));
        for (unsigned int i = 0; i < nEntries; ++i)
        {
            new (&pNewEntries[i]) Entry_140B339E0(std::move(pEntries[i]));
            pEntries[i].~Entry_140B339E0();
            pChain[i] = pNext[i];
        }
        pAllocator->Free(pEntries);
        pAllocator->Free(pNext);
        pEntries = pNewEntries;
        nCapacity = nNewCapacity;
        pNext = pChain;
    }
    else
        pChain = pNext;
    pChain[nIndex] = pBuckets[nSlot];
    pBuckets[nSlot] = nIndex;
    ++nEntries;
    return &pEntries[nIndex];
}
