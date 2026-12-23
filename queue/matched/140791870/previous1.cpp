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
// Block size to size class.
extern unsigned char g_0000000141E29770[];   // 0x0000000141E29770
// Size class to block size.
extern int g_000000014165A220[];   // 0x000000014165A220

static __forceinline void* AllocWithHook_140791870(AllocHook_14076D540 pfnAllocHook, int nSize)
{
    if (pfnAllocHook)
        return pfnAllocHook(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

static __forceinline void FreeMemory_140791870(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static __forceinline void* AllocMemory_140791870(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Block_140791D30
{
    Block_140791D30* pNext;
};

struct Chunk_140791870
{
    Block_140791D30* pBlocks;               // 0x00
    int nBlockSize;                         // 0x08
    int nBlockCount;                        // 0x0C
};

// A small-block allocator: blocks up to 0x500 bytes come from the free list of their size class.
struct BlockAllocator_140791D30
{
    Chunk_140791870* pChunks;               // 0x00
    int nChunkCount;                        // 0x08
    int nChunkSpace;                        // 0x0C
    Block_140791D30* apFreeLists[1];        // 0x10
};

// Hands out a block of nSize bytes, carving a new chunk for its size class when the free list is empty.
// 0x0000000140791870
void* sub_0000000140791870(BlockAllocator_140791D30* pThis, int nSize, bool bHeapForLarge)
{
    if (nSize == 0)
        return nullptr;
    if (nSize > 0x500 && bHeapForLarge)
        return AllocMemory_140791870(nSize);

    int nIndex = g_0000000141E29770[nSize];
    if (pThis->apFreeLists[nIndex])
    {
        Block_140791D30* pBlock = pThis->apFreeLists[nIndex];
        pThis->apFreeLists[nIndex] = pBlock->pNext;
        return pBlock;
    }

    if (pThis->nChunkCount == pThis->nChunkSpace)
    {
        int nSpace = pThis->nChunkSpace + 128;
        AllocHook_14076D540 pfnAllocHook = g_0000000141EF8698;
        Chunk_140791870* pOld = pThis->pChunks;
        pThis->nChunkSpace = nSpace;
        pThis->pChunks = (Chunk_140791870*)AllocWithHook_140791870(pfnAllocHook, nSpace * sizeof(Chunk_140791870));
        memcpy(pThis->pChunks, pOld, pThis->nChunkCount * sizeof(Chunk_140791870));
        memset(pThis->pChunks + pThis->nChunkCount, 0, 128 * sizeof(Chunk_140791870));
        FreeMemory_140791870(pOld);
    }

    int nBlockSize = g_000000014165A220[nIndex];
    int nBlockCount = 0x5000 / nBlockSize;
    int nBytes = nBlockCount * nBlockSize;
    Chunk_140791870* pChunk = pThis->pChunks + pThis->nChunkCount;
    ++pThis->nChunkCount;
    pChunk->nBlockCount = nBlockCount;
    AllocHook_14076D540 pfnAllocHook = g_0000000141EF8698;
    pChunk->nBlockSize = nBlockSize;
    pChunk->pBlocks = (Block_140791D30*)AllocWithHook_140791870(pfnAllocHook, nBytes);
    Block_140791D30* pBlock = pChunk->pBlocks;
    for (int i = 0; i < nBlockCount - 1; ++i)
    {
        Block_140791D30* pNext = (Block_140791D30*)((char*)pBlock + nBlockSize);
        pBlock->pNext = pNext;
        pBlock = pNext;
    }
    pBlock->pNext = nullptr;
    pThis->apFreeLists[nIndex] = pChunk->pBlocks->pNext;
    return pChunk->pBlocks;
}
