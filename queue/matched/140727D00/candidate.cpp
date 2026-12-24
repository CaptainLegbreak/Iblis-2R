#include <string.h>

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
// Block size to size class.
extern unsigned char g_0000000141D3A4F0[];   // 0x0000000141D3A4F0
// Size class to block size.
extern int g_0000000141578580[];   // 0x0000000141578580

static __forceinline void* AllocWithHook_140727D00(AllocHook_1406FD840 pfnAllocHook, int nSize)
{
    if (pfnAllocHook)
        return pfnAllocHook(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

static __forceinline void FreeMemory_140727D00(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static __forceinline void* AllocMemory_140727D00(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Block_140723DD0
{
    Block_140723DD0* pNext;
};

struct Chunk_140727D00
{
    Block_140723DD0* pBlocks;               // 0x00
    int nBlockSize;                         // 0x08
    int nBlockCount;                        // 0x0C
};

// A small-block allocator: blocks up to 0x500 bytes come from the free list of their size class.
struct BlockAllocator_140723DD0
{
    Chunk_140727D00* pChunks;               // 0x00
    int nChunkCount;                        // 0x08
    int nChunkSpace;                        // 0x0C
    Block_140723DD0* apFreeLists[1];        // 0x10
};

// Hands out a block of nSize bytes, carving a new chunk for its size class when the free list is empty.
// 0x0000000140727D00
void* sub_0000000140727D00(BlockAllocator_140723DD0* pThis, int nSize, bool bHeapForLarge)
{
    if (nSize == 0)
        return nullptr;
    if (nSize > 0x500 && bHeapForLarge)
        return AllocMemory_140727D00(nSize);

    int nIndex = g_0000000141D3A4F0[nSize];
    if (pThis->apFreeLists[nIndex])
    {
        Block_140723DD0* pBlock = pThis->apFreeLists[nIndex];
        pThis->apFreeLists[nIndex] = pBlock->pNext;
        return pBlock;
    }

    if (pThis->nChunkCount == pThis->nChunkSpace)
    {
        int nSpace = pThis->nChunkSpace + 128;
        AllocHook_1406FD840 pfnAllocHook = g_0000000141E09430;
        Chunk_140727D00* pOld = pThis->pChunks;
        pThis->nChunkSpace = nSpace;
        pThis->pChunks = (Chunk_140727D00*)AllocWithHook_140727D00(pfnAllocHook, nSpace * sizeof(Chunk_140727D00));
        memcpy(pThis->pChunks, pOld, pThis->nChunkCount * sizeof(Chunk_140727D00));
        memset(pThis->pChunks + pThis->nChunkCount, 0, 128 * sizeof(Chunk_140727D00));
        FreeMemory_140727D00(pOld);
    }

    int nBlockSize = g_0000000141578580[nIndex];
    int nBlockCount = 0x5000 / nBlockSize;
    int nBytes = nBlockCount * nBlockSize;
    Chunk_140727D00* pChunk = pThis->pChunks + pThis->nChunkCount;
    ++pThis->nChunkCount;
    pChunk->nBlockCount = nBlockCount;
    AllocHook_1406FD840 pfnAllocHook = g_0000000141E09430;
    pChunk->nBlockSize = nBlockSize;
    pChunk->pBlocks = (Block_140723DD0*)AllocWithHook_140727D00(pfnAllocHook, nBytes);
    Block_140723DD0* pBlock = pChunk->pBlocks;
    for (int i = 0; i < nBlockCount - 1; ++i)
    {
        Block_140723DD0* pNext = (Block_140723DD0*)((char*)pBlock + nBlockSize);
        pBlock->pNext = pNext;
        pBlock = pNext;
    }
    pBlock->pNext = nullptr;
    pThis->apFreeLists[nIndex] = pChunk->pBlocks->pNext;
    return pChunk->pBlocks;
}
