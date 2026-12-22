// Sets up a FreeType-style memory pool: allocates its first 0x20-byte block descriptor through the memory object
// (FT_Memory->alloc) for the range [pStart, pLimit), and returns FT_Err_Out_Of_Memory (0x40) when that fails.
typedef unsigned __int64 uint64_t;

struct Memory_1409F08F0;
typedef void* (*AllocFn_1409F08F0)(Memory_1409F08F0* pMemory, long nSize);

struct Memory_1409F08F0
{
    void* pUser;                            // 0x00
    AllocFn_1409F08F0 pfnAlloc;             // 0x08
};

struct Block_1409F08F0
{
    char* pCursor;                          // 0x00
    char* pStart;                           // 0x08
    char* pLimit;                           // 0x10
    uint64_t nKind;                         // 0x18
};

struct Pool_1409F08F0
{
    Memory_1409F08F0* pMemory;              // 0x00
    Block_1409F08F0* pBlock;                // 0x08
    void* pFree;                            // 0x10
    void* pExtra;                           // 0x18
};

// 0x00000001409F08F0
int sub_00000001409F08F0(Pool_1409F08F0* pPool, Memory_1409F08F0* pMemory, char* pStart, char* pLimit)
{
    Block_1409F08F0* pBlock = (Block_1409F08F0*)pMemory->pfnAlloc(pMemory, 0x20);
    if (pBlock)
    {
    pBlock->nKind = 2;
    pBlock->pStart = pStart;
    pBlock->pCursor = pStart;
    pBlock->pLimit = pLimit;
    pPool->pFree = nullptr;
    pPool->pExtra = nullptr;
    pPool->pBlock = pBlock;
    pPool->pMemory = pMemory;
    return 0;
    }
    return 0x40;
}
