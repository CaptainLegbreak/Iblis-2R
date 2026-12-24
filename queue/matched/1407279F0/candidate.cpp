// iblis: std:c++17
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

static inline void FreeMemory_1407279F0(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static __forceinline void* AllocMemory_1407279F0(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    return sub_0000000140B3AC60()->Allocate((long long)nSize, 16);
}

#include <cstring>

// A pool of fixed-size elements carved from blocks; freed elements are kept on a singly linked list.
struct Pool_1407279F0
{
    void** ppBlocks;                        // 0x00
    int nBlockCount;                        // 0x08
    int nBlockCapacity;                     // 0x0C
    void* pFree;                            // 0x10
    int nElementSize;                       // 0x18
    int nElementsPerBlock;                  // 0x1C
};

// Takes an element from the free list, carving a new block into elements when the list is empty.
// 0x00000001407279F0
void* sub_00000001407279F0(Pool_1407279F0* pPool)
{
    if (!pPool->pFree)
    {
        if (pPool->nBlockCount == pPool->nBlockCapacity)
        {
            int nGrown = (pPool->nBlockCapacity >> 1) + pPool->nBlockCapacity;
            int& nCapacity = nGrown;
            if (nCapacity < 8)
                nCapacity = 8;
            void** ppNew = (void**)AllocMemory_1407279F0(nCapacity * 8);
            memcpy(ppNew, pPool->ppBlocks, pPool->nBlockCapacity * sizeof(void*));
            FreeMemory_1407279F0(pPool->ppBlocks);
            pPool->ppBlocks = ppNew;
            pPool->nBlockCapacity = nCapacity;
        }
        void** ppBlock = &pPool->ppBlocks[pPool->nBlockCount++];
        *ppBlock = AllocMemory_1407279F0(pPool->nElementSize * pPool->nElementsPerBlock);
        int i;
        for (i = 0; i < pPool->nElementsPerBlock - 1; ++i)
            *(char**)((char*)*ppBlock + i * pPool->nElementSize) = (char*)*ppBlock + (i + 1) * pPool->nElementSize;
        *(void**)((char*)*ppBlock + (pPool->nElementsPerBlock - 1) * pPool->nElementSize) = nullptr;
        pPool->pFree = *ppBlock;
    }
    void* pElement = pPool->pFree;
    pPool->pFree = *(void**)pElement;
    return pElement;
}
