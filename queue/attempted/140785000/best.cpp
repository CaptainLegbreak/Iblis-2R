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

static inline void FreeMemory_140785000(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_140785000(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// A slot of the pool: while free, the index of the next free slot; while used, its own index.
struct Slot_140785000
{
    int nNext;
    char aData[0x14];
};

// A pool of 24-byte slots handed out by index, with a free list threaded through the slots.
struct Pool_140785000
{
    Slot_140785000* pSlots;                 // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFreeHead;                          // 0x14

    int sub_0000000140785000();
};

// Takes a slot off the free list (growing the pool by half, at least to 2 slots, when it is empty) and returns its
// index.
// 0x0000000140785000
int Pool_140785000::sub_0000000140785000()
{
    Slot_140785000* pNewSlots;
    if (nFreeHead == -1)
    {
        int nNewCapacity = nCapacity + nCapacity / 2;
        if (nNewCapacity < 2)
            nNewCapacity = 2;
        pNewSlots = (Slot_140785000*)AllocMemory_140785000(nNewCapacity * (int)sizeof(Slot_140785000));
        memset(pNewSlots, 0, nNewCapacity * sizeof(Slot_140785000));
        memcpy(pNewSlots, pSlots, nCapacity * sizeof(Slot_140785000));
        nFreeHead = nCapacity;
        for (int i = nCapacity; i < nNewCapacity - 1; ++i)
            pNewSlots[i].nNext = i + 1;
        pNewSlots[nNewCapacity - 1].nNext = -1;
        FreeMemory_140785000(pSlots);
        nCapacity = nNewCapacity;
        pSlots = pNewSlots;
    }
    else
        pNewSlots = pSlots;
    int nIndex = nFreeHead;
    nFreeHead = pNewSlots[nIndex].nNext;
    pNewSlots[nIndex].nNext = nIndex;
    ++nUsed;
    nHighWater = nHighWater > nIndex + 1 ? nHighWater : nIndex + 1;
    return nIndex;
}
