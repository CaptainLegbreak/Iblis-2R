// Takes a free index from an index pool, growing the pool by half (at least to two) when the free list is empty.
// Each slot of a free index links to the next free one; a taken slot holds its own index.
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

typedef void (*FreeHook_14076D540)(void* pMemory);
extern FreeHook_14076D540 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_140783BB0(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_140783BB0(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct IndexPool_140783BB0
{
    int* pSlots;                            // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFreeHead;                          // 0x14

    int sub_0000000140783BB0();
};

// 0x0000000140783BB0
int IndexPool_140783BB0::sub_0000000140783BB0()
{
    if (nFreeHead == -1)
    {
        int nNewCapacity = nCapacity + nCapacity / 2;
        if (nNewCapacity < 2)
            nNewCapacity = 2;
        int* pNew = (int*)AllocMemory_140783BB0(nNewCapacity * 4);
        memset(pNew, 0, (long long)nNewCapacity * sizeof(int));
        memcpy(pNew, pSlots, nCapacity * sizeof(int));
        nFreeHead = nCapacity;
        for (int i = nCapacity; i < nNewCapacity - 1; ++i)
            pNew[i] = i + 1;
        pNew[nNewCapacity - 1] = -1;
        FreeMemory_140783BB0(pSlots);
        nCapacity = nNewCapacity;
        pSlots = pNew;
    }
    int nIndex = nFreeHead;
    nFreeHead = pSlots[nIndex];
    pSlots[nIndex] = nIndex;
    ++nUsed;
    if (nHighWater < nIndex + 1)
        nHighWater = nIndex + 1;
    return nIndex;
}
