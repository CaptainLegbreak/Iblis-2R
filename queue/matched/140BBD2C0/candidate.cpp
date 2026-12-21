#include <intrin.h>

typedef unsigned long long size_t;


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

static inline void RemoveFreeBlock(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock, int nFl, int nSl)
{
    BlockHeader_140BBD210* pPrev = pBlock->pPrevFree;
    BlockHeader_140BBD210* pNext = pBlock->pNextFree;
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

static inline int TlsfFfs(unsigned int nWord)
{
    unsigned long nIndex;
    return _BitScanForward(&nIndex, nWord) ? nIndex : -1;
}

static inline void MappingSearch(size_t nSize, int* pFl, int* pSl)
{
    if (nSize >= 256)
    {
        const size_t nRound = (1 << (TlsfFlsSizet(nSize) - 5)) - 1;
        nSize += nRound;
    }
    MappingInsert(nSize, pFl, pSl);
}

static inline BlockHeader_140BBD210* SearchSuitableBlock(Control_140BBD210* pControl, int* pFl, int* pSl)
{
    int nFl = *pFl;
    int nSl = *pSl;
    unsigned int nSlMap = pControl->aSlBitmap[nFl] & (~0U << nSl);
    if (!nSlMap)
    {
        const unsigned int nFlMap = pControl->nFlBitmap & (~0U << (nFl + 1));
        if (!nFlMap)
            return 0;
        nFl = TlsfFfs(nFlMap);
        *pFl = nFl;
        nSlMap = pControl->aSlBitmap[nFl];
    }
    nSl = TlsfFfs(nSlMap);
    *pSl = nSl;
    return pControl->aBlocks[nFl][nSl];
}

// Finds and unlinks a free block of at least nSize bytes (TLSF block_locate_free); null when none is left.
// 0x0000000140BBD2C0
BlockHeader_140BBD210* sub_0000000140BBD2C0(Control_140BBD210* pControl, size_t nSize)
{
    int nFl = 0, nSl = 0;
    BlockHeader_140BBD210* pBlock = 0;
    if (nSize)
    {
        MappingSearch(nSize, &nFl, &nSl);
        if (nFl < 27)
            pBlock = SearchSuitableBlock(pControl, &nFl, &nSl);
    }
    if (pBlock)
        RemoveFreeBlock(pControl, pBlock, nFl, nSl);
    return pBlock;
}
