typedef unsigned long long size_t;
typedef long long ptrdiff_t;

int sub_0000000140A40480(const char* pFormat, ...);   // 0x0000000140A40480

struct BlockHeader_140B431C0
{
    BlockHeader_140B431C0* pPrevPhys;       // 0x00
    size_t nSize;                           // 0x08, bits 0-1 are the free and prev-free flags
    BlockHeader_140B431C0* pNextFree;       // 0x10
    BlockHeader_140B431C0* pPrevFree;       // 0x18
};

struct Control_140B431C0
{
    BlockHeader_140B431C0 tBlockNull;       // 0x00
    unsigned int nFlBitmap;                 // 0x20
    unsigned int aSlBitmap[27];             // 0x24
    BlockHeader_140B431C0* aBlocks[27][32]; // 0x90
};

void sub_0000000140B431C0(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock);   // 0x0000000140B431C0
BlockHeader_140B431C0* sub_0000000140B43270(Control_140B431C0* pControl, size_t nSize);   // 0x0000000140B43270
void* sub_0000000140B433E0(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock, size_t nSize);   // 0x0000000140B433E0

static const size_t s_nAlignSize = 8;
static const size_t s_nBlockHeaderOverhead = sizeof(size_t);
static const size_t s_nBlockStartOffset = 0x10;
static const size_t s_nBlockSizeMin = sizeof(BlockHeader_140B431C0) - sizeof(BlockHeader_140B431C0*);
static const size_t s_nBlockSizeMax = (size_t)1 << 34;

static inline size_t BlockSize(const BlockHeader_140B431C0* pBlock) { return pBlock->nSize & ~(size_t)3; }
static inline void BlockSetSize(BlockHeader_140B431C0* pBlock, size_t nSize) { pBlock->nSize = nSize | (pBlock->nSize & 3); }
static inline void BlockSetFree(BlockHeader_140B431C0* pBlock) { pBlock->nSize |= 1; }
static inline void BlockSetPrevFree(BlockHeader_140B431C0* pBlock) { pBlock->nSize |= 2; }
static inline void* BlockToPtr(const BlockHeader_140B431C0* pBlock) { return (char*)pBlock + s_nBlockStartOffset; }
static inline BlockHeader_140B431C0* OffsetToBlock(const void* pPtr, size_t nSize) { return (BlockHeader_140B431C0*)((ptrdiff_t)pPtr + nSize); }
static inline BlockHeader_140B431C0* BlockNext(const BlockHeader_140B431C0* pBlock)
{
    return OffsetToBlock(BlockToPtr(pBlock), BlockSize(pBlock) - s_nBlockHeaderOverhead);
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
    BlockSetPrevFree(pNext);
    BlockSetFree(pBlock);
}
static inline size_t AlignUp(size_t x, size_t nAlign) { return (x + (nAlign - 1)) & ~(nAlign - 1); }
static inline void* AlignPtr(const void* pPtr, size_t nAlign)
{
    return (void*)(((ptrdiff_t)pPtr + (ptrdiff_t)(nAlign - 1)) & ~((ptrdiff_t)(nAlign - 1)));
}
static inline size_t AdjustRequestSize(size_t nSize, size_t nAlign)
{
    size_t nAdjust = 0;
    if (nSize)
    {
        const size_t nAligned = AlignUp(nSize, nAlign);
        if (nAligned < s_nBlockSizeMax)
            nAdjust = nAligned > s_nBlockSizeMin ? nAligned : s_nBlockSizeMin;
    }
    return nAdjust;
}
static inline int BlockCanSplit(BlockHeader_140B431C0* pBlock, size_t nSize)
{
    return BlockSize(pBlock) >= sizeof(BlockHeader_140B431C0) + nSize;
}
static inline BlockHeader_140B431C0* BlockSplit(BlockHeader_140B431C0* pBlock, size_t nSize)
{
    BlockHeader_140B431C0* pRemaining = OffsetToBlock(BlockToPtr(pBlock), nSize - s_nBlockHeaderOverhead);
    const size_t nRemainSize = BlockSize(pBlock) - (nSize + s_nBlockHeaderOverhead);
    BlockSetSize(pRemaining, nRemainSize);
    BlockSetSize(pBlock, nSize);
    BlockMarkAsFree(pRemaining);
    return pRemaining;
}
static inline BlockHeader_140B431C0* BlockTrimFreeLeading(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock, size_t nSize)
{
    BlockHeader_140B431C0* pRemaining = pBlock;
    if (BlockCanSplit(pBlock, nSize))
    {
        pRemaining = BlockSplit(pBlock, nSize - s_nBlockHeaderOverhead);
        BlockSetPrevFree(pRemaining);
        BlockLinkNext(pBlock);
        sub_0000000140B431C0(pControl, pBlock);
    }
    return pRemaining;
}

// tlsf_memalign: finds a free block big enough for the size plus the alignment gap, trims the leading gap back into
// the free lists, and hands the block out.
// 0x0000000140B43680
void* sub_0000000140B43680(Control_140B431C0* pControl, size_t nAlign, size_t nSize)
{
    const size_t nAdjust = AdjustRequestSize(nSize, s_nAlignSize);
    const size_t nGapMinimum = sizeof(BlockHeader_140B431C0);
    const size_t nSizeWithGap = AdjustRequestSize(nAdjust + nAlign + nGapMinimum, nAlign);
    const size_t nAlignedSize = (nAdjust && nAlign > s_nAlignSize) ? nSizeWithGap : nAdjust;

    BlockHeader_140B431C0* pBlock = sub_0000000140B43270(pControl, nAlignedSize);
    if (pBlock)
    {
        void* pPtr = BlockToPtr(pBlock);
        void* pAligned = AlignPtr(pPtr, nAlign);
        size_t nGap = (size_t)((ptrdiff_t)pAligned - (ptrdiff_t)pPtr);
        if (nGap && nGap < nGapMinimum)
        {
            const size_t nGapRemain = nGapMinimum - nGap;
            const size_t nOffset = nGapRemain > nAlign ? nGapRemain : nAlign;
            const void* pNextAligned = (void*)((ptrdiff_t)pAligned + nOffset);
            pAligned = AlignPtr(pNextAligned, nAlign);
            nGap = (size_t)((ptrdiff_t)pAligned - (ptrdiff_t)pPtr);
        }
        if (nGap)
            pBlock = BlockTrimFreeLeading(pControl, pBlock, nGap);
    }
    return sub_0000000140B433E0(pControl, pBlock, nAdjust);
}
