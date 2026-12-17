typedef unsigned long long size_t;

extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)

// The TLSF (two-level segregated fit) allocator's free block header and control structure.
struct BlockHeader_140BBD210
{
    BlockHeader_140BBD210* pPrevPhys;       // 0x00
    size_t nSize;                           // 0x08, bits 0-1 are the free and prev-free flags
    BlockHeader_140BBD210* pNextFree;       // 0x10
    BlockHeader_140BBD210* pPrevFree;       // 0x18
};

struct Control_140BBD210
{
    BlockHeader_140BBD210 tBlockNull;       // 0x00
    unsigned int nFlBitmap;                 // 0x20
    unsigned int aSlBitmap[27];             // 0x24
    BlockHeader_140BBD210* aBlocks[27][32]; // 0x90
};

static inline int TlsfFls(unsigned int nWord)
{
    unsigned long nIndex;
    return _BitScanReverse(&nIndex, nWord) ? nIndex : -1;
}

static inline int TlsfFlsSizet(size_t nSize)
{
    int nHigh = (int)(nSize >> 32);
    int nBits = 0;
    if (nHigh)
        nBits = 32 + TlsfFls(nHigh);
    else
        nBits = TlsfFls((int)nSize & 0xffffffff);
    return nBits;
}

static inline void MappingInsert(size_t nSize, int* pFl, int* pSl)
{
    int nFl, nSl;
    if (nSize < 256)
    {
        nFl = 0;
        nSl = (int)nSize / (256 / 32);
    }
    else
    {
        nFl = TlsfFlsSizet(nSize);
        nSl = (int)(nSize >> (nFl - 5)) ^ (1 << 5);
        nFl -= (8 - 1);
    }
    *pFl = nFl;
    *pSl = nSl;
}

static inline void InsertFreeBlock(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock, int nFl, int nSl)
{
    BlockHeader_140BBD210* pCurrent = pControl->aBlocks[nFl][nSl];
    pBlock->pNextFree = pCurrent;
    pBlock->pPrevFree = &pControl->tBlockNull;
    pCurrent->pPrevFree = pBlock;
    pControl->aBlocks[nFl][nSl] = pBlock;
    pControl->nFlBitmap |= (1U << nFl);
    pControl->aSlBitmap[nFl] |= (1U << nSl);
}

// Links a free block into the free list for its size class (TLSF block_insert).
// 0x140BBD210
void sub_0000000140BBD210(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock)
{
    int nFl, nSl;
    MappingInsert(pBlock->nSize & ~(size_t)3, &nFl, &nSl);
    InsertFreeBlock(pControl, pBlock, nFl, nSl);
}
