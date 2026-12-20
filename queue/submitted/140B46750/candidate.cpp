// Rehashes the map into a power-of-two bucket array: allocates and fills the new buckets with -1, relinks every
// entry by its key's murmur3-finalizer hash, frees the old buckets.
#include <intrin.h>

struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};

struct Entry_140B464B0
{
    unsigned int nKey;   // 0x00
    char pad04[0x18 - 0x04];
};

struct HashMap_140B464B0
{
    unsigned int* pBuckets;   // 0x00
    Entry_140B464B0* pEntries;   // 0x08
    unsigned int* pNext;   // 0x10
    IAllocator* pAllocator;   // 0x18
    unsigned int nBucketCount;   // 0x20
    unsigned int nCount;   // 0x24
};

// 0x0000000140B46750
void sub_0000000140B46750(HashMap_140B464B0* pMap, unsigned int nBucketCount)
{
    if (nBucketCount & (nBucketCount - 1))
    {
        unsigned long nBit;
        _BitScanReverse(&nBit, nBucketCount | 1);
        nBucketCount = 1u << (nBit + 1);
    }
    unsigned int* pBuckets = (unsigned int*)pMap->pAllocator->Allocate(nBucketCount * sizeof(unsigned int), 16);
    for (unsigned int i = 0; i < nBucketCount; ++i)
    {
        pBuckets[i] = 0xFFFFFFFF;
    }
    if (pMap->pEntries)
    {
        for (unsigned int i = 0; i < pMap->nCount; ++i)
        {
            unsigned int nHash = pMap->pEntries[i].nKey;
            nHash ^= nHash >> 16;
            nHash *= 0x85EBCA6B;
            nHash ^= nHash >> 13;
            nHash *= 0xC2B2AE35;
            unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
            nSlot &= nBucketCount - 1;
            pMap->pNext[i] = pBuckets[nSlot];
            pBuckets[nSlot] = i;
        }
    }
    pMap->pAllocator->Free(pMap->pBuckets);
    pMap->nBucketCount = nBucketCount;
    pMap->pBuckets = pBuckets;
}
