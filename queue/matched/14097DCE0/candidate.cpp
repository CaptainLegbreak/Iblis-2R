// Sets up a FreeType-style memory pool: allocates its first 0x20-byte block descriptor through the memory object
// (FT_Memory->alloc) for the range [pStart, pLimit), and returns FT_Err_Out_Of_Memory (0x40) when that fails.
typedef unsigned __int64 uint64_t;

struct Memory_14097DCE0;
typedef void* (*AllocFn_14097DCE0)(Memory_14097DCE0* pMemory, long nSize);

struct Memory_14097DCE0
{
    void* pUser;                            // 0x00
    AllocFn_14097DCE0 pfnAlloc;             // 0x08
};

struct Block_14097DCE0
{
    char* pCursor;                          // 0x00
    char* pStart;                           // 0x08
    char* pLimit;                           // 0x10
    uint64_t nKind;                         // 0x18
};

struct Pool_14097DCE0
{
    Memory_14097DCE0* pMemory;              // 0x00
    Block_14097DCE0* pBlock;                // 0x08
    void* pFree;                            // 0x10
    void* pExtra;                           // 0x18
};

// 0x000000014097DCE0
int sub_000000014097DCE0(Pool_14097DCE0* pPool, Memory_14097DCE0* pMemory, char* pStart, char* pLimit)
{
    Block_14097DCE0* pBlock = (Block_14097DCE0*)pMemory->pfnAlloc(pMemory, 0x20);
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
