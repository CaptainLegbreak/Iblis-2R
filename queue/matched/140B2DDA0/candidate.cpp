struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Block_140B2DDA0
{
    IAllocator* pAllocator;                 // 0x00
    void* pMemory;                          // 0x08
    void* p10;                              // 0x10
};

struct Blocks_140B2DDA0
{
    IAllocator* pAllocator;                 // 0x00
    Block_140B2DDA0* pBlocks;               // 0x08
    unsigned int nCount;                    // 0x10
};

// Frees every block through its own allocator, then the block array itself.
// 0x0000000140B2DDA0
void sub_0000000140B2DDA0(Blocks_140B2DDA0* pList)
{
    Block_140B2DDA0* pBlock = pList->pBlocks;
    unsigned int nCount = pList->nCount;
    for (unsigned int i = 0; i < nCount; ++i, ++pBlock)
    {
        pBlock->pAllocator->Free(pBlock->pMemory);
    }

    pList->pAllocator->Free(pList->pBlocks);
}
