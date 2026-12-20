#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1407E7000(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Entry_1407E7000
{
    Shared_0000000140614050* pShared;       // 0x00
    void* pValue;                           // 0x08

    ~Entry_1407E7000()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_1407E7000(p);
        }
    }
};

struct Pool_1407E7000
{
    Entry_1407E7000** ppBlocks;             // 0x00
    void* pExtra;                           // 0x08
    unsigned int nBlocks;                   // 0x10
    unsigned int nCapacity;                 // 0x14
};

// Releases every entry of every 128-entry block, frees the blocks, the block table and the extra buffer.
// 0x00000001407E7000
void sub_00000001407E7000(Pool_1407E7000* pPool)
{
    if (!pPool->ppBlocks)
        return;

    for (unsigned int i = 0; i < pPool->nBlocks; ++i)
    {
        Entry_1407E7000* pBlock = pPool->ppBlocks[i];
        for (Entry_1407E7000* p = pBlock; p != pBlock + 128; ++p)
            p->~Entry_1407E7000();
        if (pBlock)
            Free_1407E7000(pBlock);
    }
    if (pPool->ppBlocks)
        Free_1407E7000(pPool->ppBlocks);
    pPool->ppBlocks = nullptr;
    pPool->nBlocks = 0;
    pPool->nCapacity = 0;
    if (pPool->pExtra)
        Free_1407E7000(pPool->pExtra);
    pPool->pExtra = nullptr;
}
