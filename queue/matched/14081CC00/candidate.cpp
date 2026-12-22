#include "D2R/Allocator.h"

struct BlockPool_140823B30
{
    void* pFreeHead;            // 0x00
    BlockPool_140823B30* pSelf; // 0x08
    char* pBuffer;              // 0x10
    void* pUnk18;               // 0x18
    void* pUnk20;               // 0x20
    void* pUnk28;               // 0x28
    unsigned char bActive;      // 0x30
    char* pStorage;             // 0x38
    void* pUnk40;               // 0x40
    void* pUnk48;               // 0x48
    unsigned int nBlocks;       // 0x50
    unsigned int nBytes;        // 0x54
    unsigned char nMultiple;    // 0x58
};
BlockPool_140823B30* sub_0000000140823B30(BlockPool_140823B30* pPool, int nBlockSize, unsigned char nMultiple, unsigned int nBytes, char* pBuffer);   // 0x0000000140823B30

struct InsertResult_140820900
{
    void* pNode;
    bool bInserted;
};
void sub_0000000140820900(void* pMap, InsertResult_140820900* pResult, void* pNode);   // 0x0000000140820900

// Spare blocks kept for reuse, and the totals over every block of the pool.
struct Cache_14081CC00
{
    BlockPool_140823B30* pFree;             // 0x00
    char unk0x08[0x08];
    unsigned int nLive;                     // 0x10
    unsigned int nFree;                     // 0x14
    unsigned int nBlockBytes;               // 0x18
    unsigned int nMade;                     // 0x1C
    char unk0x20[0x04];
    unsigned int nUsedBytes;                // 0x24
};

struct Pool_14081CC00
{
    Cache_14081CC00* pCache;                // 0x00
    int nUnit;                              // 0x08
    unsigned char nMultiple;                // 0x0C
    char unk0x0D[0x03];
    char tTree[0x20];                       // 0x10
    BlockPool_140823B30* pPartial;          // 0x30

    void* sub_000000014081CC00();
};

static __forceinline unsigned int BytesOf(BlockPool_140823B30* pBlock, int nUnit)
{
    return pBlock->nBytes / (pBlock->nMultiple * nUnit) * pBlock->nMultiple;
}

// Takes an item from the pool: from the partly used block, or from a block taken from the cache or newly made.
// 0x000000014081CC00
void* Pool_14081CC00::sub_000000014081CC00()
{
    BlockPool_140823B30* pBlock = pPartial;
    if (pBlock)
    {
        if (pBlock->nBlocks == 1)
        {
            BlockPool_140823B30* pNext = (BlockPool_140823B30*)pBlock->pUnk40;
            pPartial = pNext;
            if (pNext)
                pNext->pUnk48 = nullptr;
            pBlock->pUnk40 = nullptr;
            pBlock->pUnk48 = nullptr;
        }
    }
    else
    {
        Cache_14081CC00* pC = pCache;
        int nUnitSize = nUnit;
        unsigned char nUnits = nMultiple;
        pBlock = pC->pFree;
        if (pBlock)
        {
            pC->pFree = (BlockPool_140823B30*)pBlock->pUnk40;
            --pC->nFree;
            if (pBlock->nMultiple != nUnits)
            {
                pC->nUsedBytes -= BytesOf(pBlock, nUnitSize);
                sub_0000000140823B30(pBlock, nUnitSize, nUnits, pC->nBlockBytes, pBlock->pStorage);
                pC->nUsedBytes += BytesOf(pBlock, nUnitSize);
            }
        }
        else
        {
            void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
            pBlock = pMemory ? sub_0000000140823B30((BlockPool_140823B30*)pMemory, nUnitSize, nUnits, pC->nBlockBytes, nullptr) : nullptr;
            pC->nUsedBytes += BytesOf(pBlock, nUnitSize);
            ++pC->nMade;
        }
        ++pC->nLive;
        InsertResult_140820900 tResult;
        sub_0000000140820900(tTree, &tResult, &pBlock->pUnk18);
        pBlock->pUnk48 = nullptr;
        pBlock->pUnk40 = nullptr;
        if (pBlock->nBlocks != 1)
            pPartial = pBlock;
    }
    void** pItem = (void**)pBlock->pFreeHead;
    pBlock->pFreeHead = *pItem;
    --pBlock->nBlocks;
    return pItem;
}
