// iblis: std:c++17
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

static inline void FreeMemory_140791B70(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static __forceinline void* AllocMemory_140791B70(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    return sub_0000000140BB4BD0()->Allocate((long long)nSize, 16);
}

#include <cstring>

// A pool of fixed-size elements carved from blocks; freed elements are kept on a singly linked list.
struct Pool_140791B70
{
    void** ppBlocks;                        // 0x00
    int nBlockCount;                        // 0x08
    int nBlockCapacity;                     // 0x0C
    void* pFree;                            // 0x10
    int nElementSize;                       // 0x18
    int nElementsPerBlock;                  // 0x1C
};

// Takes an element from the free list, carving a new block into elements when the list is empty.
// 0x0000000140791B70
void* sub_0000000140791B70(Pool_140791B70* pPool)
{
    if (!pPool->pFree)
    {
        if (pPool->nBlockCount == pPool->nBlockCapacity)
        {
            int nGrown = (pPool->nBlockCapacity >> 1) + pPool->nBlockCapacity;
            int& nCapacity = nGrown;
            if (nCapacity < 8)
                nCapacity = 8;
            void** ppNew = (void**)AllocMemory_140791B70(nCapacity * 8);
            memcpy(ppNew, pPool->ppBlocks, pPool->nBlockCapacity * sizeof(void*));
            FreeMemory_140791B70(pPool->ppBlocks);
            pPool->ppBlocks = ppNew;
            pPool->nBlockCapacity = nCapacity;
        }
        void** ppBlock = &pPool->ppBlocks[pPool->nBlockCount++];
        *ppBlock = AllocMemory_140791B70(pPool->nElementSize * pPool->nElementsPerBlock);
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
