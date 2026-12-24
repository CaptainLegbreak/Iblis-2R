struct Block_1409A4860
{
    char _unk0x00[0x8];
    Block_1409A4860* pPrev;             // 0x08
    Block_1409A4860* pNext;             // 0x10
    unsigned long long nSize;           // 0x18
    unsigned long long nUsed;           // 0x20
    char _unk0x28[0x10];
    void* pMemory;                      // 0x38
};

struct BlockList_1409A4860
{
    Block_1409A4860* pHead;             // 0x00
    Block_1409A4860* pTail;             // 0x08

};

// Appends a block to a list given by its head and tail.
__forceinline void PushBack_1409A4860(Block_1409A4860*& pHead, Block_1409A4860*& pTail, Block_1409A4860* pBlock)
{
    pBlock->pNext = nullptr;
    if (pTail)
        pTail->pNext = pBlock;
    pTail = pBlock;
    if (!pHead)
        pHead = pBlock;
}

struct Pool_1409A4860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pMemory, unsigned long long nSize);

    char _unk0x08[0x40];
    Block_1409A4860* pFirst;            // 0x48
    Block_1409A4860* pCurrent;          // 0x50
    BlockList_1409A4860 tFree;          // 0x58
    char _unk0x68[0x20];
    unsigned long long nUsed;           // 0x88
    char _unk0x90[0x10];
    unsigned long long nOverhead;       // 0xA0

    void FreeBlock(Block_1409A4860* pBlock);
};

// Unlinks a block from the live list, returns its memory and appends the block to the free list.
// 0x00000001409A4860
void Pool_1409A4860::FreeBlock(Block_1409A4860* pBlock)
{
    if (pFirst == pBlock)
        pFirst = pBlock->pNext;
    if (pCurrent == pBlock)
        pCurrent = nullptr;
    if (pBlock->pPrev)
        pBlock->pPrev->pNext = pBlock->pNext;
    if (pBlock->pNext)
        pBlock->pNext->pPrev = pBlock->pPrev;
    nUsed -= pBlock->nUsed;
    Release(pBlock->pMemory, pBlock->nSize);
    PushBack_1409A4860(tFree.pHead, tFree.pTail, pBlock);
    nOverhead -= 0x40;
}
