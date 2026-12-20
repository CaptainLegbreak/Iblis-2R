// Rehashes the map into a power-of-two bucket array: allocates and fills the new buckets with -1, relinks every
// entry by its 64-bit key's murmur3 (fmix64) hash, frees the old buckets.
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

struct Entry_140B46640
{
    unsigned long long nKey;   // 0x00
};

struct HashMap_140B46640
{
    unsigned int* pBuckets;   // 0x00
    Entry_140B46640* pEntries;   // 0x08
    unsigned int* pNext;   // 0x10
    IAllocator* pAllocator;   // 0x18
    unsigned int nBucketCount;   // 0x20
    unsigned int nCount;   // 0x24
};

// 0x0000000140B46640
void sub_0000000140B46640(HashMap_140B46640* pMap, unsigned int nBucketCount)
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
            unsigned long long nHash = pMap->pEntries[i].nKey;
            nHash ^= nHash >> 33;
            nHash *= 0xFF51AFD7ED558CCD;
            nHash ^= nHash >> 33;
            nHash *= 0xC4CEB9FE1A85EC53;
            unsigned long long nSlot = (nHash >> 33) ^ (unsigned int)nHash;
            nSlot &= nBucketCount - 1;
            pMap->pNext[i] = pBuckets[nSlot];
            pBuckets[nSlot] = i;
        }
    }
    pMap->pAllocator->Free(pMap->pBuckets);
    pMap->nBucketCount = nBucketCount;
    pMap->pBuckets = pBuckets;
}
