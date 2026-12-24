#include <intrin.h>

typedef unsigned long long size_t;


// The TLSF (two-level segregated fit) allocator's free block header and control structure.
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

static inline void RemoveFreeBlock(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock, int nFl, int nSl)
{
    BlockHeader_140B431C0* pPrev = pBlock->pPrevFree;
    BlockHeader_140B431C0* pNext = pBlock->pNextFree;
    pNext->pPrevFree = pPrev;
    pPrev->pNextFree = pNext;

    /* If this block is the head of the free list, set new head. */
    if (pControl->aBlocks[nFl][nSl] == pBlock)
    {
        pControl->aBlocks[nFl][nSl] = pNext;

        /* If the new head is null, clear the bitmap. */
        if (pNext == &pControl->tBlockNull)
        {
            pControl->aSlBitmap[nFl] &= ~(1U << nSl);

            /* If the second bitmap is now empty, clear the fl bitmap. */
            if (!pControl->aSlBitmap[nFl])
                pControl->nFlBitmap &= ~(1U << nFl);
        }
    }
}

// Unlinks a free block from the free list for its size class (TLSF block_remove).
// 0x0000000140B43100
void sub_0000000140B43100(Control_140B431C0* pControl, BlockHeader_140B431C0* pBlock)
{
    int nFl, nSl;
    MappingInsert(pBlock->nSize & ~(size_t)3, &nFl, &nSl);
    RemoveFreeBlock(pControl, pBlock, nFl, nSl);
}
