typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static inline void Free_140E7C6E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140E7C6E0
{
    unsigned long long nKey;                // 0x00
    void* pData;                            // 0x08
    unsigned long long nExtra;              // 0x10
};

// Blocks of 0x80 entries, each owning a heap allocation, plus one more owned buffer.
struct Pool_140E7C6E0
{
    Entry_140E7C6E0** ppBlocks;             // 0x00
    void* pExtra;                           // 0x08
    unsigned int nBlocks;                   // 0x10
    unsigned int nCapacity;                 // 0x14

    void sub_0000000140E7C6E0();
};

// Frees every entry's allocation, every block, the block list and the extra buffer, and empties the pool.
// 0x0000000140E7C6E0
void Pool_140E7C6E0::sub_0000000140E7C6E0()
{
    if (!ppBlocks)
        return;
    for (unsigned int i = 0; i < nBlocks; ++i)
    {
        Entry_140E7C6E0* pBlock = ppBlocks[i];
        for (int j = 0; j < 0x80; ++j)
        {
            if (pBlock[j].pData)
                Free_140E7C6E0(pBlock[j].pData);
            pBlock[j].pData = nullptr;
        }
        if (pBlock)
            Free_140E7C6E0(pBlock);
    }
    if (ppBlocks)
        Free_140E7C6E0(ppBlocks);
    ppBlocks = nullptr;
    *(unsigned long long*)&nBlocks = 0;
    if (pExtra)
        Free_140E7C6E0(pExtra);
    pExtra = nullptr;
}
