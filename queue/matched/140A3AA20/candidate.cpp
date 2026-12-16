struct IAllocator_140A3AA20
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Block_140A3AA20
{
    Block_140A3AA20* pNext;         // 0x00
    unsigned int nUsed;             // 0x08
    unsigned int nPad0C;            // 0x0C
    char aData[0xFF0];              // 0x10
};

struct BlockPool_140A3AA20
{
    IAllocator_140A3AA20* pAllocator;   // 0x00
    Block_140A3AA20* pFree;             // 0x08
};

struct Arena_140A3AA20
{
    BlockPool_140A3AA20* pPool;     // 0x00
    void* p08;                      // 0x08
    Block_140A3AA20* pCurrent;      // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);
};

// 0x0000000140A3AA20
void* Arena_140A3AA20::Allocate(unsigned int nSize, unsigned int nAlign)
{
    Block_140A3AA20* pBlock = pCurrent;
    unsigned int nOffset = (pBlock->nUsed + nAlign - 1) & -nAlign;
    if (nOffset > sizeof(pBlock->aData) - nSize)
    {
        BlockPool_140A3AA20* pBlockPool = pPool;
        Block_140A3AA20* pNew = pBlockPool->pFree;
        if (pNew)
        {
            pBlockPool->pFree = pNew->pNext;
        }
        else
        {
            pNew = (Block_140A3AA20*)pBlockPool->pAllocator->Alloc(sizeof(Block_140A3AA20), 0x10);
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
