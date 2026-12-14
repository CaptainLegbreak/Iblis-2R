struct IAllocator_140B691F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Block_140B691F0
{
    IAllocator_140B691F0* pAllocator;       // 0x00
    void* pMemory;                          // 0x08
    char unk0x10[8];
};

struct Pool_140B691F0
{
    IAllocator_140B691F0* pAllocator;       // 0x00
    Block_140B691F0* pBlocks;               // 0x08
    unsigned int nBlocks;                   // 0x10
    char unk0x14[0x40 - 0x14];
};

struct Object_140B691F0
{
    char unk0x00[0x18];
    Pool_140B691F0 aPools[1];               // 0x18
};

// Frees the first nPools pools: every block's memory through its own allocator, then the block array itself.
// 0x0000000140B691F0
void sub_0000000140B691F0(Object_140B691F0* pThis, unsigned int nPools)
{
    for (unsigned int i = 0; i < nPools; ++i)
    {
        Pool_140B691F0* pPool = &pThis->aPools[i];
        unsigned int nBlocks = pPool->nBlocks;
        Block_140B691F0* pBlock = pPool->pBlocks;
        for (unsigned int j = 0; j < nBlocks; ++j, ++pBlock)
            pBlock->pAllocator->Free(pBlock->pMemory);
        pPool->pAllocator->Free(pPool->pBlocks);
    }
}
