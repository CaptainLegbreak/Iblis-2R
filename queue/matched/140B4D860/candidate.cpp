struct Allocator_140B4D860;
struct AllocatorVtbl_140B4D860
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140B4D860* pThis, unsigned int nSize, unsigned int nAlign);
};
struct Allocator_140B4D860
{
    AllocatorVtbl_140B4D860* pVtbl;
};

// A page of fixed-size blocks; the header sits after the blocks it manages.
struct Page_140B4D860
{
    Page_140B4D860* pNext;   // 0x00
    Page_140B4D860* pPrev;   // 0x08
    void* pFree;             // 0x10
    unsigned int nBytes;     // 0x18
    unsigned int nBlockSize; // 0x1C
    unsigned int nBlocks;    // 0x20
    bool bFull;              // 0x24
    void* pMemory;           // 0x28
};

struct Pool_140B4D860
{
    Allocator_140B4D860* pAllocator; // 0x00
    unsigned int nBlockSize;         // 0x08
    unsigned int nBlocksPerPage;     // 0x0C
    unsigned int nAlign;             // 0x10
    char aUnk14[0x8C - 0x14];
    unsigned int nTotalBlocks; // 0x8C
};

// Allocates a new page for the pool, sets up its header after the blocks and counts the new blocks.
// 0x0000000140B4D860
Page_140B4D860* sub_0000000140B4D860(Pool_140B4D860* pPool)
{
    unsigned int nBytes = pPool->nBlockSize * pPool->nBlocksPerPage;
    Allocator_140B4D860* pAllocator = pPool->pAllocator;
    void* (*pfnAlloc)(Allocator_140B4D860*, unsigned int, unsigned int) = pAllocator->pVtbl->Alloc;
    char* pMemory = static_cast<char*>(pfnAlloc(pAllocator, nBytes + sizeof(Page_140B4D860), pPool->nAlign));
    Page_140B4D860* pPage = reinterpret_cast<Page_140B4D860*>(pMemory + nBytes);
    unsigned int nBlockSize = pPool->nBlockSize;
    pPage->pNext = pPage;
    pPage->pPrev = pPage;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [=]() -> Page_140B4D860*
    {
    pPage->pMemory = pMemory;
    pPage->nBytes = nBytes;
    pPage->nBlocks = nBytes / nBlockSize;
    pPage->pFree = 0;
    pPage->nBlockSize = nBlockSize;
    pPage->bFull = false;
    pPool->nTotalBlocks += pPool->nBlocksPerPage;
    return pPage;
    }();
}
