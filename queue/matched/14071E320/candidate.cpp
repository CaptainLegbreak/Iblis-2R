extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
extern char g_0000000141E80BB1;   // 0x0000000141E80BB1

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

template <typename T>
inline const T& Max(const T& a, const T& b)
{
    return a > b ? a : b;
}

struct ArenaEntry_14071E320
{
    char* pData;                            // 0x00
    int nSize;                              // 0x08
    bool bHeap;                             // 0x0C
};

// A scratch arena: allocations come from one buffer until it is full, then from the heap.
struct Arena_14071E320
{
    char* pBuffer;                          // 0x00
    int nUsed;                              // 0x08
    int nTotal;                             // 0x0C
    int nPeak;                              // 0x10
    int nCapacity;                          // 0x14
    ArenaEntry_14071E320* pEntries;         // 0x18
    int nEntryCount;                        // 0x20
    int nEntryCapacity;                     // 0x24
};

// Allocates a block from the arena, from the heap when the buffer has no room, and records it.
// 0x000000014071E320
void* sub_000000014071E320(Arena_14071E320* pArena, int nSize)
{
    if (pArena->nEntryCount == pArena->nEntryCapacity)
    {
        int nCapacity = pArena->nEntryCapacity + (pArena->nEntryCapacity >> 1);
        AllocHook_1406FD840 pfnAllocHook = g_0000000141E09430;
        pArena->nEntryCapacity = nCapacity;
        int nBytes = nCapacity * sizeof(ArenaEntry_14071E320);
        ArenaEntry_14071E320* pEntries;
        if (pfnAllocHook)
            pEntries = (ArenaEntry_14071E320*)pfnAllocHook(nBytes, 16, "", 0, "");
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            pEntries = (ArenaEntry_14071E320*)pfnAlloc(pAllocator, (long long)nBytes, 16);
        }
        memcpy(pEntries, pArena->pEntries, pArena->nEntryCount * sizeof(ArenaEntry_14071E320));
        FreeMemory(pArena->pEntries);
        pArena->pEntries = pEntries;
    }

    int nAligned = (nSize + 15) & ~15;
    ArenaEntry_14071E320* pEntry = &pArena->pEntries[pArena->nEntryCount];
    pEntry->nSize = nAligned;
    if (pArena->nUsed + nAligned > pArena->nCapacity)
    {
        g_0000000141E80BB1 = g_0000000141E80BB1 ? g_0000000141E80BB1 : 1;
        pEntry->pData = (char*)AllocMemory(nSize);
        pEntry->bHeap = true;
    }
    else
    {
        pEntry->pData = pArena->pBuffer + pArena->nUsed;
        pEntry->bHeap = false;
        pArena->nUsed += nAligned;
    }
    pArena->nTotal += nAligned;
    pArena->nPeak = Max(pArena->nPeak, pArena->nTotal);
    ++pArena->nEntryCount;
    return pEntry->pData;
}
