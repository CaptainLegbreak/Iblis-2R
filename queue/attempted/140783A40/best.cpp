extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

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

static inline void FreeMemory_14076D540(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14076D540(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

template <class T> __forceinline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

struct Item_140783A40
{
    int nNext;                              // 0x00  next free slot, or the slot's own index while in use
    char unk0x04[0x10C];
};

// Slots handed out from a free list, grown by half (at least 2) when it runs out.
struct Pool_140783A40
{
    Item_140783A40* pItems;                 // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFree;                              // 0x14

    int Acquire();
};

// 0x0000000140783A40
int Pool_140783A40::Acquire()
{
    if (nFree == -1)
    {
        int nNew = nCapacity / 2 + nCapacity;
        if (nNew < 2)
            nNew = 2;
        Item_140783A40* pNew = (Item_140783A40*)AllocMemory_14076D540(nNew * (int)sizeof(Item_140783A40));
        memset(pNew, 0, nNew * sizeof(Item_140783A40));
        memcpy(pNew, pItems, nCapacity * sizeof(Item_140783A40));
        nFree = nCapacity;
        for (long long i = nCapacity; i < nNew - 1; ++i)
            pNew[i].nNext = (int)i + 1;
        pNew[nNew - 1].nNext = -1;
        FreeMemory_14076D540(pItems);
        nCapacity = nNew;
        pItems = pNew;
    }
    const int nIndex = nFree;
    nFree = pItems[nIndex].nNext;
    pItems[nIndex].nNext = nIndex;
    ++nUsed;
    nHighWater = Max(nHighWater, nIndex + 1);
    return nIndex;
}
