#include <intrin.h>

struct Allocator_140B33B50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B33B50
{
    unsigned int nHash;             // 0x00
    unsigned char pad04[0x14];
};

struct HashIndex_140B33B50
{
    unsigned int* pBuckets;         // 0x00 (first entry per bucket, -1 when empty)
    Entry_140B33B50* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10 (next entry in the same bucket)
    Allocator_140B33B50* pAllocator;// 0x18
    unsigned int nBuckets;          // 0x20
    unsigned int nEntries;          // 0x24
};

// Rebuilds the bucket heads for a new bucket count (rounded up to a power of two) and relinks every entry.
// 0x0000000140B33B50
void sub_0000000140B33B50(HashIndex_140B33B50* pThis, unsigned int nBuckets)
{
    if (nBuckets & (nBuckets - 1))
    {
        unsigned long nBit;
        _BitScanReverse(&nBit, nBuckets | 1);
        nBuckets = 1u << (nBit + 1);
    }
    unsigned int* pBuckets = static_cast<unsigned int*>(pThis->pAllocator->Allocate((unsigned long long)nBuckets * 4, 0x10));
    for (unsigned int i = 0; i < nBuckets; ++i)
        pBuckets[i] = 0xFFFFFFFF;
    if (pThis->pEntries)
    {
        for (unsigned int i = 0; i < pThis->nEntries; ++i)
        {
            unsigned long long nSlot = pThis->pEntries[i].nHash & (nBuckets - 1);
            pThis->pNext[i] = pBuckets[nSlot];
            pBuckets[nSlot] = i;
        }
    }
    pThis->pAllocator->Free(pThis->pBuckets);
    pThis->nBuckets = nBuckets;
    pThis->pBuckets = pBuckets;
}
