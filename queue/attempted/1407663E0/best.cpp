#include <algorithm>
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

typedef void (*FreeHook_1407663E0)(void* pMemory);
extern FreeHook_1407663E0 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_1407663E0)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1407663E0 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_1407663E0(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_1407663E0(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Slot_1407663E0
{
    char unk0x00[0x14];
    int nNext;                              // 0x14: next free slot while free, its own index while used
    char unk0x18[0x20 - 0x18];
};

// A pool of 0x20-byte slots with a free list threaded through them.
struct Pool_1407663E0
{
    Slot_1407663E0* pSlots;                 // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFreeHead;                          // 0x14
};

// Takes a slot from the free list, growing the pool by half when it is empty; returns its index.
// 0x00000001407663E0
int sub_00000001407663E0(Pool_1407663E0* pPool)
{
    Slot_1407663E0* pSlots;
    if (pPool->nFreeHead == -1)
    {
        int nCapacity = (std::max)(pPool->nCapacity / 2 + pPool->nCapacity, 2);
        pSlots = (Slot_1407663E0*)AllocMemory_1407663E0(nCapacity * (int)sizeof(Slot_1407663E0));
        memset(pSlots, 0, sizeof(Slot_1407663E0) * nCapacity);
        memcpy(pSlots, pPool->pSlots, pPool->nCapacity * sizeof(Slot_1407663E0));
        long long nFirst = pPool->nCapacity;
        long long nLast = (long long)nCapacity - 1;
        pPool->nFreeHead = (int)nFirst;
        int nNext = (int)nFirst;
        for (long long i = nFirst; i < nLast; ++i)
            pSlots[i].nNext = ++nNext;
        pSlots[nLast].nNext = -1;
        FreeMemory_1407663E0(pPool->pSlots);
        pPool->nCapacity = nCapacity;
        pPool->pSlots = pSlots;
    }
    else
    {
        pSlots = pPool->pSlots;
    }
    int nIndex = pPool->nFreeHead;
    pPool->nFreeHead = pSlots[nIndex].nNext;
    pSlots[nIndex].nNext = nIndex;
    ++pPool->nUsed;
    pPool->nHighWater = (std::max)(pPool->nHighWater, nIndex + 1);
    return nIndex;
}
