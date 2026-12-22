typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static inline void Free_140F00A10(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140F00A10
{
    unsigned long long nKey;                // 0x00
    void* pData;                            // 0x08
    unsigned long long nExtra;              // 0x10
};

// Blocks of 0x80 entries, each owning a heap allocation, plus one more owned buffer.
struct Pool_140F00A10
{
    Entry_140F00A10** ppBlocks;             // 0x00
    void* pExtra;                           // 0x08
    unsigned int nBlocks;                   // 0x10
    unsigned int nCapacity;                 // 0x14

    void sub_0000000140F00A10();
};

// Frees every entry's allocation, every block, the block list and the extra buffer, and empties the pool.
// 0x0000000140F00A10
void Pool_140F00A10::sub_0000000140F00A10()
{
    if (!ppBlocks)
        return;
    for (unsigned int i = 0; i < nBlocks; ++i)
    {
        Entry_140F00A10* pBlock = ppBlocks[i];
        for (int j = 0; j < 0x80; ++j)
        {
            if (pBlock[j].pData)
                Free_140F00A10(pBlock[j].pData);
            pBlock[j].pData = nullptr;
        }
        if (pBlock)
            Free_140F00A10(pBlock);
    }
    if (ppBlocks)
        Free_140F00A10(ppBlocks);
    ppBlocks = nullptr;
    *(unsigned long long*)&nBlocks = 0;
    if (pExtra)
        Free_140F00A10(pExtra);
    pExtra = nullptr;
}
