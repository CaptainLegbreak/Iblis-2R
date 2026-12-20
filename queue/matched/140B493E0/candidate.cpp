#include <intrin.h>

struct IAllocator_140B493E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B493E0
{
    unsigned int nKey;                      // 0x00
    char pad04[0xC];
};

// A hash map chained through index lists, buckets sized to a power of two.
struct HashMap_140B493E0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B493E0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140B493E0* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24

    void Rehash(unsigned int nBuckets);
};

// Rebuilds the bucket table with at least nBuckets buckets (rounded up to a power of two), relinking every entry.
// 0x0000000140B493E0
void HashMap_140B493E0::Rehash(unsigned int nBuckets)
{
    if (nBuckets & (nBuckets - 1))
    {
        unsigned long nBit;
        _BitScanReverse(&nBit, nBuckets | 1);
        nBuckets = 1u << (nBit + 1);
    }
    unsigned int* pNewBuckets = (unsigned int*)pAllocator->Alloc((unsigned long long)nBuckets * 4, 16);
    for (unsigned int i = 0; i < nBuckets; ++i)
        pNewBuckets[i] = 0xFFFFFFFF;
    if (pEntries)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            unsigned int nHash = pEntries[i].nKey;
            nHash ^= nHash >> 16;
            nHash *= 0x85EBCA6B;
            nHash ^= nHash >> 13;
            nHash *= 0xC2B2AE35;
            unsigned long long nSlot = ((unsigned long long)nHash ^ (nHash >> 16)) & (nBuckets - 1);
            pNext[i] = pNewBuckets[nSlot];
            pNewBuckets[nSlot] = i;
        }
    }
    pAllocator->Free(pBuckets);
    nBucketCount = nBuckets;
    pBuckets = pNewBuckets;
}
