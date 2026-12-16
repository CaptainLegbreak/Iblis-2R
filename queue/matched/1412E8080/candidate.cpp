void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the allocation size is passed in ecx (0x1000) and the block comes back in rax: malloc's shape

struct Block_1412E8080
{
    Block_1412E8080* pNext;                 // 0x00
    unsigned long long nUsed;               // 0x08
    unsigned char aData[0xFF0];             // 0x10
};

struct Pool_1412E8080
{
    int nError;                             // 0x00
    unsigned char aUnknown04[0x40 - 0x04];
    Block_1412E8080* pBlocks;               // 0x40
};

// Carves nSize bytes from the pool's current 4 KB block, chaining a new block when it is full (error 2 when out of memory).
// 0x00000001412E8080
void* sub_00000001412E8080(Pool_1412E8080* pPool, unsigned long long nSize)
{
    Block_1412E8080* pBlock = pPool->pBlocks;
    unsigned long long nUsed = pBlock->nUsed;
    if (nUsed + nSize <= sizeof(pBlock->aData))
    {
        pBlock->nUsed = nUsed + nSize;
        return &pBlock->aData[nUsed];
    }

    pBlock = (Block_1412E8080*)sub_0000000141585E48(sizeof(Block_1412E8080));
    if (!pBlock)
    {
        pPool->nError = 2;
        return nullptr;
    }
    pBlock->pNext = pPool->pBlocks;
    pPool->pBlocks = pBlock;
    pBlock->nUsed = nSize;
    return pBlock->aData;
}
