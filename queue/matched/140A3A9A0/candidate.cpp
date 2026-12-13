struct Allocator_0000000140A3A9A0
{
    virtual void Unk0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Block_0000000140A3A9A0
{
    Block_0000000140A3A9A0* pNext;          // 0x00
    int nUsed;                              // 0x08
};

struct Pool_0000000140A3A9A0
{
    Allocator_0000000140A3A9A0* pAllocator; // 0x00
    Block_0000000140A3A9A0* pFree;          // 0x08
};

struct Arena_0000000140A3A9A0
{
    Pool_0000000140A3A9A0* pPool;           // 0x00
    Block_0000000140A3A9A0* pFirst;         // 0x08
    Block_0000000140A3A9A0* pCurrent;       // 0x10
    Block_0000000140A3A9A0* pLast;          // 0x18
    int nOffset;                            // 0x20
    bool bReady;                            // 0x24
};

// Hands every block back to the old pool, switches to the new pool and starts over with one fresh block.
// 0x0000000140A3A9A0
void sub_0000000140A3A9A0(Arena_0000000140A3A9A0* pArena, Pool_0000000140A3A9A0* pPool)
{
    Block_0000000140A3A9A0* pBlock = pArena->pFirst;
    while (pBlock)
    {
        Block_0000000140A3A9A0* pNext = pBlock->pNext;
        Pool_0000000140A3A9A0* pOld = pArena->pPool;
        pBlock->pNext = pOld->pFree;
        pOld->pFree = pBlock;
        pBlock = pNext;
    }

    pArena->pPool = pPool;
    Block_0000000140A3A9A0* pNew = pPool->pFree;
    if (pNew)
        pPool->pFree = pNew->pNext;
    else
        pNew = (Block_0000000140A3A9A0*)pPool->pAllocator->Alloc(0x1000, 0x10);
    pNew->pNext = nullptr;
    pNew->nUsed = 0;
    pArena->pFirst = pNew;
    pArena->pCurrent = pNew;
    pArena->pLast = pNew;
    pArena->nOffset = 0;
    pArena->bReady = true;
}
