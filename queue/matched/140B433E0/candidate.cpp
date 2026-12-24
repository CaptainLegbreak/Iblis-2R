typedef unsigned long long size_t;

// The TLSF (two-level segregated fit) allocator's free block header and control structure.
struct BlockHeader_140B431C0
{
    BlockHeader_140B431C0* pPrevPhys;       // 0x00
    size_t nSize;                           // 0x08, bits 0-1 are the free and prev-free flags
    BlockHeader_140B431C0* pNextFree;       // 0x10
    BlockHeader_140B431C0* pPrevFree;       // 0x18
};

struct Control_140B431C0;

void sub_0000000140B431C0(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock);   // 0x0000000140B431C0

static const size_t kBlockHeaderFree = 1;
static const size_t kBlockHeaderPrevFree = 2;
static const size_t kBlockHeaderOverhead = sizeof(size_t);
static const size_t kBlockStartOffset = 0x10;

static inline size_t BlockSize(const BlockHeader_140B431C0* pBlock)
{
    return pBlock->nSize & ~(kBlockHeaderFree | kBlockHeaderPrevFree);
}

static inline void BlockSetSize(BlockHeader_140B431C0* pBlock, size_t nSize)
{
    pBlock->nSize = nSize | (pBlock->nSize & (kBlockHeaderFree | kBlockHeaderPrevFree));
}

static inline BlockHeader_140B431C0* OffsetToBlock(const void* p, size_t nOffset)
{
    return (BlockHeader_140B431C0*)((size_t)p + nOffset);
}

static inline void* BlockToPtr(const BlockHeader_140B431C0* pBlock)
{
    return (void*)((const char*)pBlock + kBlockStartOffset);
}

static inline BlockHeader_140B431C0* BlockNext(const BlockHeader_140B431C0* pBlock)
{
    return OffsetToBlock(BlockToPtr(pBlock), BlockSize(pBlock) - kBlockHeaderOverhead);
}

static inline BlockHeader_140B431C0* BlockLinkNext(BlockHeader_140B431C0* pBlock)
{
    BlockHeader_140B431C0* pNext = BlockNext(pBlock);
    pNext->pPrevPhys = pBlock;
    return pNext;
}

static inline void BlockMarkAsFree(BlockHeader_140B431C0* pBlock)
{
    BlockHeader_140B431C0* pNext = BlockLinkNext(pBlock);
    pNext->nSize |= kBlockHeaderPrevFree;
    pBlock->nSize |= kBlockHeaderFree;
}

static inline void BlockMarkAsUsed(BlockHeader_140B431C0* pBlock)
{
    BlockHeader_140B431C0* pNext = BlockNext(pBlock);
    pNext->nSize &= ~kBlockHeaderPrevFree;
    pBlock->nSize &= ~kBlockHeaderFree;
}

static inline BlockHeader_140B431C0* BlockSplit(BlockHeader_140B431C0* pBlock, size_t nSize)
{
    BlockHeader_140B431C0* pRemaining = OffsetToBlock(BlockToPtr(pBlock), nSize - kBlockHeaderOverhead);
    size_t nRemainSize = BlockSize(pBlock) - (nSize + kBlockHeaderOverhead);
    BlockSetSize(pRemaining, nRemainSize);
    BlockSetSize(pBlock, nSize);
    BlockMarkAsFree(pRemaining);
    return pRemaining;
}

static inline void BlockTrimFree(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock, size_t nSize)
{
    if (BlockSize(pBlock) >= sizeof(BlockHeader_140B431C0) + nSize)
    {
        BlockHeader_140B431C0* pRemaining = BlockSplit(pBlock, nSize);
        BlockLinkNext(pBlock);
        pRemaining->nSize |= kBlockHeaderPrevFree;
        sub_0000000140B431C0(pControl, pRemaining);
    }
}

// TLSF block_prepare_used: trims the block to size, marks it used and returns its payload.
// 0x0000000140B433E0
void* sub_0000000140B433E0(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock, size_t nSize)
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
