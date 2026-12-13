struct Allocator_140BC7C00;
struct AllocatorVtbl_140BC7C00
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140BC7C00* pThis, unsigned int nSize, unsigned int nAlign);
};
struct Allocator_140BC7C00
{
    AllocatorVtbl_140BC7C00* pVtbl;
};

// A page of fixed-size blocks; the header sits after the blocks it manages.
struct Page_140BC7C00
{
    Page_140BC7C00* pNext;                  // 0x00
    Page_140BC7C00* pPrev;                  // 0x08
    void* pFree;                            // 0x10
    unsigned int nBytes;                    // 0x18
    unsigned int nBlockSize;                // 0x1C
    unsigned int nBlocks;                   // 0x20
    bool bFull;                             // 0x24
    void* pMemory;                          // 0x28
};

struct Pool_140BC7C00
{
    Allocator_140BC7C00* pAllocator;        // 0x00
    unsigned int nBlockSize;                // 0x08
    unsigned int nBlocksPerPage;            // 0x0C
    unsigned int nAlign;                    // 0x10
    char aUnk14[0x8C - 0x14];
    unsigned int nTotalBlocks;              // 0x8C
};

// Allocates a new page for the pool, sets up its header after the blocks and counts the new blocks.
// 0x0000000140BC7C00
Page_140BC7C00* sub_0000000140BC7C00(Pool_140BC7C00* pPool)
{
    unsigned int nBytes = pPool->nBlockSize * pPool->nBlocksPerPage;
    Allocator_140BC7C00* pAllocator = pPool->pAllocator;
    void* (*pfnAlloc)(Allocator_140BC7C00*, unsigned int, unsigned int) = pAllocator->pVtbl->Alloc;
    char* pMemory = static_cast<char*>(pfnAlloc(pAllocator, nBytes + sizeof(Page_140BC7C00), pPool->nAlign));
    Page_140BC7C00* pPage = reinterpret_cast<Page_140BC7C00*>(pMemory + nBytes);
    unsigned int nBlockSize = pPool->nBlockSize;
    pPage->pNext = pPage;
    pPage->pPrev = pPage;
    pPage->pMemory = pMemory;
    pPage->nBytes = nBytes;
    pPage->nBlocks = nBytes / nBlockSize;
    pPage->pFree = 0;
    pPage->nBlockSize = nBlockSize;
    pPage->bFull = false;
    pPool->nTotalBlocks += pPool->nBlocksPerPage;
    return pPage;
}
