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
void sub_0000000140B43100(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock);   // 0x0000000140B43100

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

static inline BlockHeader_140B431C0* BlockFromPtr(const void* p)
{
    return (BlockHeader_140B431C0*)((char*)p - kBlockStartOffset);
}

static inline BlockHeader_140B431C0* BlockAbsorb(BlockHeader_140B431C0* pPrev, BlockHeader_140B431C0* pBlock)
{
    pPrev->nSize += BlockSize(pBlock) + kBlockHeaderOverhead;
    BlockLinkNext(pPrev);
    return pPrev;
}

static inline BlockHeader_140B431C0* BlockMergePrev(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock)
{
    if (pBlock->nSize & kBlockHeaderPrevFree)
    {
        BlockHeader_140B431C0* pPrev = pBlock->pPrevPhys;
        sub_0000000140B43100(pControl, pPrev);
        pBlock = BlockAbsorb(pPrev, pBlock);
    }
    return pBlock;
}

static inline BlockHeader_140B431C0* BlockMergeNext(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock)
{
    BlockHeader_140B431C0* pNext = BlockNext(pBlock);
    if (pNext->nSize & kBlockHeaderFree)
    {
        sub_0000000140B43100(pControl, pNext);
        pBlock = BlockAbsorb(pBlock, pNext);
    }
    return pBlock;
}

// TLSF free: marks the block free, merges it with free neighbours and puts it back on the free lists.
// 0x0000000140B437E0
void sub_0000000140B437E0(Control_140B431C0* pControl, void* p)
{
    if (p)
    {
        BlockHeader_140B431C0* pBlock = BlockFromPtr(p);
        BlockMarkAsFree(pBlock);
        pBlock = BlockMergePrev(pControl, pBlock);
        pBlock = BlockMergeNext(pControl, pBlock);
        sub_0000000140B431C0(pControl, pBlock);
    }
}
