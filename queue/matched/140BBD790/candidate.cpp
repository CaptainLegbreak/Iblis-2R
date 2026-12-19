// TLSF allocator: builds the control structure at the start of the memory and adds the rest as the first pool
// (tlsf_create_with_pool).

typedef unsigned long long size_t;
typedef long long ptrdiff_t;

int sub_0000000140ABA270(const char* pFormat, ...);   // 0x0000000140ABA270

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

void sub_0000000140BBD210(Control_140BBD210* pControl, BlockHeader_140BBD210* pBlock);   // 0x0000000140BBD210

enum
{
    ALIGN_SIZE_140BBD790 = 8,
};
static const size_t s_nAlignSize_140BBD790 = ALIGN_SIZE_140BBD790;
static const size_t s_nBlockHeaderOverhead_140BBD790 = sizeof(size_t);
static const size_t s_nBlockSizeMin_140BBD790 = sizeof(BlockHeader_140BBD210) - sizeof(BlockHeader_140BBD210*);
static const size_t s_nBlockSizeMax_140BBD790 = (size_t)1 << 34;

static inline void ControlConstruct_140BBD790(Control_140BBD210* pControl)
{
    pControl->tBlockNull.pNextFree = &pControl->tBlockNull;
    pControl->tBlockNull.pPrevFree = &pControl->tBlockNull;
    pControl->nFlBitmap = 0;
    for (int i = 0; i < 27; ++i)
    {
        pControl->aSlBitmap[i] = 0;
        for (int j = 0; j < 32; ++j)
            pControl->aBlocks[i][j] = &pControl->tBlockNull;
    }
}

static inline void* TlsfCreate_140BBD790(void* pMemory)
{
    if (((ptrdiff_t)pMemory % ALIGN_SIZE_140BBD790) != 0)
    {
        sub_0000000140ABA270("tlsf_create: Memory must be aligned to %u bytes.\n", (unsigned int)s_nAlignSize_140BBD790);
        return nullptr;
    }
    ControlConstruct_140BBD790((Control_140BBD210*)pMemory);
    return pMemory;
}

static inline void* TlsfAddPool_140BBD790(void* pTlsf, void* pMemory, size_t nBytes)
{
    const size_t nPoolOverhead = 2 * s_nBlockHeaderOverhead_140BBD790;
    const size_t nPoolBytes = (nBytes - nPoolOverhead) & ~(s_nAlignSize_140BBD790 - 1);

    if (((ptrdiff_t)pMemory % ALIGN_SIZE_140BBD790) != 0)
    {
        sub_0000000140ABA270("tlsf_add_pool: Memory must be aligned by %u bytes.\n", (unsigned int)s_nAlignSize_140BBD790);
        return nullptr;
    }

    if (nPoolBytes < s_nBlockSizeMin_140BBD790 || nPoolBytes > s_nBlockSizeMax_140BBD790)
    {
        sub_0000000140ABA270("tlsf_add_pool: Memory size must be between 0x%x and 0x%x00 bytes.\n",
                             (unsigned int)(nPoolOverhead + s_nBlockSizeMin_140BBD790),
                             (unsigned int)((nPoolOverhead + s_nBlockSizeMax_140BBD790) / 256));
        return nullptr;
    }

    BlockHeader_140BBD210* pBlock = (BlockHeader_140BBD210*)((char*)pMemory - s_nBlockHeaderOverhead_140BBD790);
    pBlock->nSize = nPoolBytes | (pBlock->nSize & 3);
    pBlock->nSize |= 1;
    pBlock->nSize &= ~(size_t)2;
    sub_0000000140BBD210((Control_140BBD210*)pTlsf, pBlock);

    BlockHeader_140BBD210* pNext = (BlockHeader_140BBD210*)((char*)pBlock + sizeof(size_t) * 2 + (pBlock->nSize & ~(size_t)3) -
                                                             s_nBlockHeaderOverhead_140BBD790);
    pNext->pPrevPhys = pBlock;
    pNext->nSize = 0;
    pNext->nSize &= ~(size_t)1;
    pNext->nSize |= 2;
    return pMemory;
}

// 0x0000000140BBD790
void* sub_0000000140BBD790(void* pMemory, size_t nBytes)
{
    void* pTlsf = TlsfCreate_140BBD790(pMemory);
    TlsfAddPool_140BBD790(pTlsf, (char*)pMemory + sizeof(Control_140BBD210), nBytes - sizeof(Control_140BBD210));
    return pTlsf;
}
