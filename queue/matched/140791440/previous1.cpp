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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D540)(void* pMemory);
extern FreeHook_14076D540 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern char g_0000000141F6FE58;   // 0x0000000141F6FE58

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

template <typename T>
inline const T& Max(const T& a, const T& b)
{
    return a > b ? a : b;
}

struct ArenaEntry_140791440
{
    char* pData;                            // 0x00
    int nSize;                              // 0x08
    bool bHeap;                             // 0x0C
};

// A scratch arena: allocations come from one buffer until it is full, then from the heap.
struct Arena_140791440
{
    char* pBuffer;                          // 0x00
    int nUsed;                              // 0x08
    int nTotal;                             // 0x0C
    int nPeak;                              // 0x10
    int nCapacity;                          // 0x14
    ArenaEntry_140791440* pEntries;         // 0x18
    int nEntryCount;                        // 0x20
    int nEntryCapacity;                     // 0x24
};

// Allocates a block from the arena, from the heap when the buffer has no room, and records it.
// 0x0000000140791440
void* sub_0000000140791440(Arena_140791440* pArena, int nSize)
{
    if (pArena->nEntryCount == pArena->nEntryCapacity)
    {
        int nCapacity = pArena->nEntryCapacity + (pArena->nEntryCapacity >> 1);
        AllocHook_14076D540 pfnAllocHook = g_0000000141EF8698;
        pArena->nEntryCapacity = nCapacity;
        int nBytes = nCapacity * sizeof(ArenaEntry_140791440);
        ArenaEntry_140791440* pEntries;
        if (pfnAllocHook)
            pEntries = (ArenaEntry_140791440*)pfnAllocHook(nBytes, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            pEntries = (ArenaEntry_140791440*)pfnAlloc(pAllocator, (long long)nBytes, 16);
        }
        memcpy(pEntries, pArena->pEntries, pArena->nEntryCount * sizeof(ArenaEntry_140791440));
        FreeMemory(pArena->pEntries);
        pArena->pEntries = pEntries;
    }

    int nAligned = (nSize + 15) & ~15;
    ArenaEntry_140791440* pEntry = &pArena->pEntries[pArena->nEntryCount];
    pEntry->nSize = nAligned;
    if (pArena->nUsed + nAligned > pArena->nCapacity)
    {
        g_0000000141F6FE58 = g_0000000141F6FE58 ? g_0000000141F6FE58 : 1;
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
