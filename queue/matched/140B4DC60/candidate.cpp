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

struct Allocator_140B4D860;
struct Pool_140B4D860
{
    Allocator_140B4D860* pAllocator; // 0x00
    unsigned int nBlockSize;         // 0x08
    unsigned int nBlocksPerPage;     // 0x0C
    unsigned int nAlign;             // 0x10
    char aUnk14[0x18 - 0x14];
    Page_140B4D860* pPartialFirst;   // 0x18  pages with free blocks (list head)
    Page_140B4D860* pPartialLast;    // 0x20
    Page_140B4D860* pSpareFirst;     // 0x28  empty pages kept for reuse (list head)
    Page_140B4D860* pSpareLast;      // 0x30
    void* aPageMemory[8];            // 0x38
    char aUnk78[0x88 - 0x78];
    unsigned int nAllocated;         // 0x88
    unsigned int nTotalBlocks;       // 0x8C
    unsigned int nSpare;             // 0x90
};

Page_140B4D860* sub_0000000140B4D860(Pool_140B4D860* pPool);   // 0x0000000140B4D860
struct sub_0000000140B4D810_Object;
void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4D8E0

inline Page_140B4D860* Head_140B4DC60(Page_140B4D860** ppFirst)
{
    return reinterpret_cast<Page_140B4D860*>(ppFirst);
}

__forceinline void Unlink_140B4DC60(Page_140B4D860* pPage)
{
    pPage->pPrev->pNext = pPage->pNext;
    pPage->pNext->pPrev = pPage->pPrev;
    pPage->pPrev = pPage;
    pPage->pNext = pPage;
}

inline bool AddPageMemory_140B4DC60(Pool_140B4D860* pPool, Page_140B4D860* pPage)
{
    for (void*& pSlot : pPool->aPageMemory)
    {
        if (!pSlot)
        {
            pSlot = pPage->pMemory;
            return true;
        }
    }
    return false;
}

// Takes a block from the pool: from the first page that has free blocks, else from a spare or a new page (whose
// memory is recorded in the first empty slot, the slots being reset when none is empty).
// 0x0000000140B4DC60
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPoolArg)
{
    Pool_140B4D860* pPool = (Pool_140B4D860*)pPoolArg;
    unsigned int nIndex = 0;
    Page_140B4D860* pHead = Head_140B4DC60(&pPool->pPartialFirst);
    Page_140B4D860* pFirst = pHead->pNext;
    Page_140B4D860* pPage = pFirst == pHead ? nullptr : pFirst;
    if (pPage)
    { 
        if (pPage->nBlocks == 1)
            Unlink_140B4DC60(pPage);
    }
    else
    {
        Page_140B4D860* pSpare = Head_140B4DC60(&pPool->pSpareFirst);
        pPage = pPool->pSpareFirst;
        if (pPage != pSpare)
        {
            Unlink_140B4DC60(pPage);
            --pPool->nSpare;
        }
        else
        {
            pPage = sub_0000000140B4D860(pPool);
        }
        if (!pPage->bFull)
        {
            if (!AddPageMemory_140B4DC60(pPool, pPage))
            {
                sub_0000000140B4D8E0((sub_0000000140B4D810_Object*)pPool);
                pPool->aPageMemory[0] = pPage->pMemory;
            }
        }
        if (pPage->nBlocks != 1)
        {
            Page_140B4D860* pPartial = Head_140B4DC60(&pPool->pPartialFirst);
            pPage->pPrev = pPartial->pPrev;
            // non-original: uses that leave no code; they only weigh the values for the register allocator
            { bool bUse = false; if (pPartial->pPrev) bUse = (nIndex) != 0; if (bUse) { for (int nOnce = 1; nOnce; --nOnce) {} } }
            pPage->pNext = pPartial;
            pPartial->pPrev = pPage;
            pPage->pPrev->pNext = pPage;
        }
    }

    ++pPool->nAllocated;
    --pPool->nTotalBlocks;
    void* pBlock = pPage->pFree;
    unsigned int nBlocks;
    if (!pBlock)
    {
        char* pCursor = (char*)pPage->pMemory;
        // non-original: a use that leaves no code; it only weighs the values for the register allocator
        { bool q_ = false; if (pCursor) q_ = (pPool) != 0; if (q_) { for (int nOnce = 1; nOnce; --nOnce) {} } }
        nBlocks = pPage->nBlocks;
        for (; nIndex < nBlocks - 1; ++nIndex)
        {
            *(char**)pCursor = pCursor + pPage->nBlockSize;
            pCursor += pPage->nBlockSize;
            nBlocks = pPage->nBlocks;
        }
        pBlock = pPage->pMemory;
        pPage->pFree = pBlock;
    }
    else
        nBlocks = pPage->nBlocks;
    pPage->pFree = *(void**)pBlock;
    pPage->nBlocks = nBlocks - 1;
    return pBlock;
}
