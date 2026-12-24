struct Allocator_00000001409C7CB0
{
    virtual void Unk0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Block_00000001409C7CB0
{
    Block_00000001409C7CB0* pNext;          // 0x00
    int nUsed;                              // 0x08
};

struct Pool_00000001409C7CB0
{
    Allocator_00000001409C7CB0* pAllocator; // 0x00
    Block_00000001409C7CB0* pFree;          // 0x08
};

struct Arena_00000001409C7CB0
{
    Pool_00000001409C7CB0* pPool;           // 0x00
    Block_00000001409C7CB0* pFirst;         // 0x08
    Block_00000001409C7CB0* pCurrent;       // 0x10
    Block_00000001409C7CB0* pLast;          // 0x18
    int nOffset;                            // 0x20
    bool bReady;                            // 0x24
};

// Hands every block back to the old pool, switches to the new pool and starts over with one fresh block.
// 0x00000001409C7CB0
void sub_00000001409C7CB0(Arena_00000001409C7CB0* pArena, Pool_00000001409C7CB0* pPool)
{
    Block_00000001409C7CB0* pBlock = pArena->pFirst;
    while (pBlock)
    {
        Block_00000001409C7CB0* pNext = pBlock->pNext;
        Pool_00000001409C7CB0* pOld = pArena->pPool;
        pBlock->pNext = pOld->pFree;
        pOld->pFree = pBlock;
        pBlock = pNext;
    }

    pArena->pPool = pPool;
    Block_00000001409C7CB0* pNew = pPool->pFree;
    if (pNew)
        pPool->pFree = pNew->pNext;
    else
        pNew = (Block_00000001409C7CB0*)pPool->pAllocator->Alloc(0x1000, 0x10);
    pNew->pNext = nullptr;
    pNew->nUsed = 0;
    pArena->pFirst = pNew;
    pArena->pCurrent = pNew;
    pArena->pLast = pNew;
    pArena->nOffset = 0;
    pArena->bReady = true;
}
