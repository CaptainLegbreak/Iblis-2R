typedef unsigned long long size_t;

// The TLSF (two-level segregated fit) allocator's free block header and control structure.
struct BlockHeader_140BBD210
{
    BlockHeader_140BBD210* pPrevPhys;       // 0x00
    size_t nSize;                           // 0x08, bits 0-1 are the free and prev-free flags
    BlockHeader_140BBD210* pNextFree;       // 0x10
    BlockHeader_140BBD210* pPrevFree;       // 0x18
};

struct Control_140BBD210;

void sub_0000000140BBD210(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock);   // 0x0000000140BBD210

static const size_t kBlockHeaderFree = 1;
static const size_t kBlockHeaderPrevFree = 2;
static const size_t kBlockHeaderOverhead = sizeof(size_t);
static const size_t kBlockStartOffset = 0x10;

static inline size_t BlockSize(const BlockHeader_140BBD210* pBlock)
{
    return pBlock->nSize & ~(kBlockHeaderFree | kBlockHeaderPrevFree);
}

static inline void BlockSetSize(BlockHeader_140BBD210* pBlock, size_t nSize)
{
    pBlock->nSize = nSize | (pBlock->nSize & (kBlockHeaderFree | kBlockHeaderPrevFree));
}

static inline BlockHeader_140BBD210* OffsetToBlock(const void* p, size_t nOffset)
{
    return (BlockHeader_140BBD210*)((size_t)p + nOffset);
}

static inline void* BlockToPtr(const BlockHeader_140BBD210* pBlock)
{
    return (void*)((const char*)pBlock + kBlockStartOffset);
}

static inline BlockHeader_140BBD210* BlockNext(const BlockHeader_140BBD210* pBlock)
{
    return OffsetToBlock(BlockToPtr(pBlock), BlockSize(pBlock) - kBlockHeaderOverhead);
}

static inline BlockHeader_140BBD210* BlockLinkNext(BlockHeader_140BBD210* pBlock)
{
    BlockHeader_140BBD210* pNext = BlockNext(pBlock);
    pNext->pPrevPhys = pBlock;
    return pNext;
}

static inline void BlockMarkAsFree(BlockHeader_140BBD210* pBlock)
{
    BlockHeader_140BBD210* pNext = BlockLinkNext(pBlock);
    pNext->nSize |= kBlockHeaderPrevFree;
    pBlock->nSize |= kBlockHeaderFree;
}

static inline void BlockMarkAsUsed(BlockHeader_140BBD210* pBlock)
{
    BlockHeader_140BBD210* pNext = BlockNext(pBlock);
    pNext->nSize &= ~kBlockHeaderPrevFree;
    pBlock->nSize &= ~kBlockHeaderFree;
}

static inline BlockHeader_140BBD210* BlockSplit(BlockHeader_140BBD210* pBlock, size_t nSize)
{
    BlockHeader_140BBD210* pRemaining = OffsetToBlock(BlockToPtr(pBlock), nSize - kBlockHeaderOverhead);
    size_t nRemainSize = BlockSize(pBlock) - (nSize + kBlockHeaderOverhead);
    BlockSetSize(pRemaining, nRemainSize);
    BlockSetSize(pBlock, nSize);
    BlockMarkAsFree(pRemaining);
    return pRemaining;
}

static inline void BlockTrimFree(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock, size_t nSize)
{
    if (BlockSize(pBlock) >= sizeof(BlockHeader_140BBD210) + nSize)
    {
        BlockHeader_140BBD210* pRemaining = BlockSplit(pBlock, nSize);
        BlockLinkNext(pBlock);
        pRemaining->nSize |= kBlockHeaderPrevFree;
        sub_0000000140BBD210(pControl, pRemaining);
    }
}

// TLSF block_prepare_used: trims the block to size, marks it used and returns its payload.
// 0x0000000140BBD430
void* sub_0000000140BBD430(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock, size_t nSize)
{
    void* p = 0;
    if (pBlock)
    {
        BlockTrimFree(pControl, pBlock, nSize);
        BlockMarkAsUsed(pBlock);
        p = BlockToPtr(pBlock);
    }
    return p;
}
