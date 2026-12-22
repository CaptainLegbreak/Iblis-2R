#include <cstring>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_140785170)(void* pMemory);
extern FreeHook_140785170 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_140785170)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_140785170 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_140785170(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_140785170(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Slot_140785170
{
    int nNext;                              // 0x00
    char pad0x04[0x3C];
};

// A pool of 64-byte slots with an index free list; slots that are in use hold their own index.
struct Pool_140785170
{
    Slot_140785170* pSlots;                 // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFirstFree;                         // 0x14

    int sub_0000000140785170();
};

// Takes a slot off the free list, growing the pool by half when it is empty; returns the slot's index.
// 0x0000000140785170
int Pool_140785170::sub_0000000140785170()
{
    if (nFirstFree == -1)
    {
        int nNewCapacity = nCapacity + nCapacity / 2;
        if (nNewCapacity < 2)
            nNewCapacity = 2;
        Slot_140785170* pData = (Slot_140785170*)AllocMemory_140785170(nNewCapacity * (int)sizeof(Slot_140785170));
        memset(pData, 0, sizeof(Slot_140785170) * nNewCapacity);
        memcpy(pData, pSlots, sizeof(Slot_140785170) * nCapacity);
        nFirstFree = nCapacity;
        for (int i = nCapacity; i < nNewCapacity - 1; ++i)
            pData[i].nNext = i + 1;
        pData[nNewCapacity - 1].nNext = -1;
        FreeMemory_140785170(pSlots);
        nCapacity = nNewCapacity;
        pSlots = pData;
    }
    int nIndex = nFirstFree;
    nFirstFree = pSlots[nIndex].nNext;
    pSlots[nIndex].nNext = nIndex;
    ++nUsed;
    if (nHighWater < nIndex + 1)
        nHighWater = nIndex + 1;
    return nIndex;
}
