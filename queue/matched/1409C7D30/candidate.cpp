struct IAllocator_1409C7D30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Block_1409C7D30
{
    Block_1409C7D30* pNext;         // 0x00
    unsigned int nUsed;             // 0x08
    unsigned int nPad0C;            // 0x0C
    char aData[0xFF0];              // 0x10
};

struct BlockPool_1409C7D30
{
    IAllocator_1409C7D30* pAllocator;   // 0x00
    Block_1409C7D30* pFree;             // 0x08
};

struct Arena_1409C7D30
{
    BlockPool_1409C7D30* pPool;     // 0x00
    void* p08;                      // 0x08
    Block_1409C7D30* pCurrent;      // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);
};

// 0x00000001409C7D30
void* Arena_1409C7D30::Allocate(unsigned int nSize, unsigned int nAlign)
{
    Block_1409C7D30* pBlock = pCurrent;
    unsigned int nOffset = (pBlock->nUsed + nAlign - 1) & -nAlign;
    if (nOffset > sizeof(pBlock->aData) - nSize)
    {
        BlockPool_1409C7D30* pBlockPool = pPool;
        Block_1409C7D30* pNew = pBlockPool->pFree;
        if (pNew)
        {
            pBlockPool->pFree = pNew->pNext;
        }
        else
        {
            pNew = (Block_1409C7D30*)pBlockPool->pAllocator->Alloc(sizeof(Block_1409C7D30), 0x10);
        }
        pNew->pNext = nullptr;
        pBlock->pNext = pNew;
        pBlock = pNew;
        pCurrent = pNew;
        nOffset = 0;
    }
    pBlock->nUsed = nOffset + nSize;
    return pBlock->aData + nOffset;
}
