// Sets up a hashed id pool: rounds the bucket count up to a power of two, allocates the buckets and marks them
// empty (-1), then allocates as many zeroed 16-byte entries and links them all into the free list by index.

#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

typedef void* (__thiscall *AllocateFunction_14076FAC0)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    const AllocateFunction_14076FAC0 pfnAllocate = (*(AllocateFunction_14076FAC0**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}

struct Entry_14076FAC0
{
    char unk0x00[0xC];
    int nNext;                              // 0x0C
};

// An array whose free entries are linked by index.
struct IdPool_14076FAC0
{
    Entry_14076FAC0* pEntries;              // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14
};

struct HashPool_14076FAC0
{
    IdPool_14076FAC0 tPool;                 // 0x00
    int* pBuckets;                          // 0x18
    int nBucketCount;                       // 0x20
};

inline int NextPowerOfTwo(int nValue)
{
    nValue |= nValue >> 1;
    nValue |= nValue >> 2;
    nValue |= nValue >> 4;
    nValue |= nValue >> 8;
    nValue |= nValue >> 16;
    return nValue + 1;
}

// 0x000000014076FAC0
void sub_000000014076FAC0(HashPool_14076FAC0* pHash, int nSize)
{
    if (nSize & (nSize - 1))
        nSize = NextPowerOfTwo(nSize);
    pHash->nBucketCount = nSize;
    pHash->pBuckets = (int*)AllocMemory(nSize * (int)sizeof(int));
    for (int i = 0; i < pHash->nBucketCount; ++i)
        pHash->pBuckets[i] = -1;

    IdPool_14076FAC0& tPool = pHash->tPool;
    const int nCapacity = pHash->nBucketCount;
    if (nCapacity == 0)
    {
        tPool.pEntries = 0;
        tPool.nCount = 0;
        tPool.nCapacity = 0;
        tPool.nEnd = 0;
        tPool.nFree = -1;
        return;
    }
    tPool.pEntries = (Entry_14076FAC0*)AllocMemory(nCapacity * (int)sizeof(Entry_14076FAC0));
    memset(tPool.pEntries, 0, nCapacity * sizeof(Entry_14076FAC0));
    tPool.nCapacity = nCapacity;
    tPool.nCount = 0;
    tPool.nEnd = 0;
    tPool.nFree = 0;
    for (int i = 0; i < tPool.nCapacity - 1; ++i)
        tPool.pEntries[i].nNext = i + 1;
    tPool.pEntries[tPool.nCapacity - 1].nNext = -1;
}
