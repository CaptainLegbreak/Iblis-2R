extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memcpy, memset)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D5F0)(void* pMemory);
extern FreeHook_14076D5F0 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076D5F0)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D5F0 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_14076D5F0(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14076D5F0(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Slot_140766540
{
    char aData[0x24];
    int nNext;                              // 0x24  next free slot, or the slot's own index while in use
    char aPad[0x30 - 0x28];
};

// A slot pool that grows by half when its free list runs out.
struct Pool_140766540
{
    Slot_140766540* pSlots;                 // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFreeHead;                          // 0x14
};

// Takes a slot off the free list, growing the pool first if it is empty, and returns its index.
// 0x0000000140766540
int sub_0000000140766540(Pool_140766540* pPool)
{
    if (pPool->nFreeHead == -1)
    {
        int nNew = pPool->nCapacity + pPool->nCapacity / 2;
        if (nNew < 2)
            nNew = 2;
        Slot_140766540* pSlots = (Slot_140766540*)AllocMemory_14076D5F0(nNew * (int)sizeof(Slot_140766540));
        memset(pSlots, 0, nNew * sizeof(Slot_140766540));
        memcpy(pSlots, pPool->pSlots, pPool->nCapacity * sizeof(Slot_140766540));
        pPool->nFreeHead = pPool->nCapacity;
        for (int i = pPool->nCapacity; i < nNew - 1; ++i)
            pSlots[i].nNext = i + 1;
        pSlots[nNew - 1].nNext = -1;
        FreeMemory_14076D5F0(pPool->pSlots);
        pPool->nCapacity = nNew;
        pPool->pSlots = pSlots;
    }
    int nIndex = pPool->nFreeHead;
    pPool->nFreeHead = pPool->pSlots[nIndex].nNext;
    pPool->pSlots[nIndex].nNext = nIndex;
    ++pPool->nUsed;
    pPool->nHighWater = pPool->nHighWater > nIndex + 1 ? pPool->nHighWater : nIndex + 1;
    return nIndex;
}
