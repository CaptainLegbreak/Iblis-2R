#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140775EE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Entry_140775EE0
{
    Shared_00000001405A5060* pShared;       // 0x00
    void* pValue;                           // 0x08

    ~Entry_140775EE0()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_140775EE0(p);
        }
    }
};

struct Pool_140775EE0
{
    Entry_140775EE0** ppBlocks;             // 0x00
    void* pExtra;                           // 0x08
    unsigned int nBlocks;                   // 0x10
    unsigned int nCapacity;                 // 0x14
};

// Releases every entry of every 128-entry block, frees the blocks, the block table and the extra buffer.
// 0x0000000140775EE0
void sub_0000000140775EE0(Pool_140775EE0* pPool)
{
    if (!pPool->ppBlocks)
        return;

    for (unsigned int i = 0; i < pPool->nBlocks; ++i)
    {
        Entry_140775EE0* pBlock = pPool->ppBlocks[i];
        for (Entry_140775EE0* p = pBlock; p != pBlock + 128; ++p)
            p->~Entry_140775EE0();
        if (pBlock)
            Free_140775EE0(pBlock);
    }
    if (pPool->ppBlocks)
        Free_140775EE0(pPool->ppBlocks);
    pPool->ppBlocks = nullptr;
    pPool->nBlocks = 0;
    pPool->nCapacity = 0;
    if (pPool->pExtra)
        Free_140775EE0(pPool->pExtra);
    pPool->pExtra = nullptr;
}
