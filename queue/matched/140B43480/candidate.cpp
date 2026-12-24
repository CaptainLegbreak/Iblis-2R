// TLSF allocator: builds the control structure at the start of the memory and adds the rest as the first pool
// (tlsf_create_with_pool).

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

enum
{
    ALIGN_SIZE_140B43480 = 8,
};
static const size_t s_nAlignSize_140B43480 = ALIGN_SIZE_140B43480;
static const size_t s_nBlockHeaderOverhead_140B43480 = sizeof(size_t);
static const size_t s_nBlockSizeMin_140B43480 = sizeof(BlockHeader_140B431C0) - sizeof(BlockHeader_140B431C0*);
static const size_t s_nBlockSizeMax_140B43480 = (size_t)1 << 34;

static inline void ControlConstruct_140B43480(Control_140B431C0* pControl)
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

static inline void* TlsfCreate_140B43480(void* pMemory)
{
    if (((ptrdiff_t)pMemory % ALIGN_SIZE_140B43480) != 0)
    {
        sub_0000000140A40480("tlsf_create: Memory must be aligned to %u bytes.\n", (unsigned int)s_nAlignSize_140B43480);
        return nullptr;
    }
    ControlConstruct_140B43480((Control_140B431C0*)pMemory);
    return pMemory;
}

static inline void* TlsfAddPool_140B43480(void* pTlsf, void* pMemory, size_t nBytes)
{
    const size_t nPoolOverhead = 2 * s_nBlockHeaderOverhead_140B43480;
    const size_t nPoolBytes = (nBytes - nPoolOverhead) & ~(s_nAlignSize_140B43480 - 1);

    if (((ptrdiff_t)pMemory % ALIGN_SIZE_140B43480) != 0)
    {
        sub_0000000140A40480("tlsf_add_pool: Memory must be aligned by %u bytes.\n", (unsigned int)s_nAlignSize_140B43480);
        return nullptr;
    }

    if (nPoolBytes < s_nBlockSizeMin_140B43480 || nPoolBytes > s_nBlockSizeMax_140B43480)
    {
        sub_0000000140A40480("tlsf_add_pool: Memory size must be between 0x%x and 0x%x00 bytes.\n",
                             (unsigned int)(nPoolOverhead + s_nBlockSizeMin_140B43480),
                             (unsigned int)((nPoolOverhead + s_nBlockSizeMax_140B43480) / 256));
        return nullptr;
    }

    BlockHeader_140B431C0* pBlock = (BlockHeader_140B431C0*)((char*)pMemory - s_nBlockHeaderOverhead_140B43480);
    pBlock->nSize = nPoolBytes | (pBlock->nSize & 3);
    pBlock->nSize |= 1;
    pBlock->nSize &= ~(size_t)2;
    sub_0000000140B431C0((Control_140B431C0*)pTlsf, pBlock);

    BlockHeader_140B431C0* pNext = (BlockHeader_140B431C0*)((char*)pBlock + sizeof(size_t) * 2 + (pBlock->nSize & ~(size_t)3) -
                                                             s_nBlockHeaderOverhead_140B43480);
    pNext->pPrevPhys = pBlock;
    pNext->nSize = 0;
    pNext->nSize &= ~(size_t)1;
    pNext->nSize |= 2;
    return pMemory;
}

// 0x0000000140B43480
void* sub_0000000140B43480(void* pMemory, size_t nBytes)
{
    void* pTlsf = TlsfCreate_140B43480(pMemory);
    TlsfAddPool_140B43480(pTlsf, (char*)pMemory + sizeof(Control_140B431C0), nBytes - sizeof(Control_140B431C0));
    return pTlsf;
}
