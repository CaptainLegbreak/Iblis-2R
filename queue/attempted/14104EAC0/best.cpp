typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

void sub_000000014104EA30(void* pMemory, void* pUnused, int nSize);   // 0x000000014104EA30

struct Block_14104EAC0
{
    void* pUnknown00;                       // 0x00
    void* pMemory;                          // 0x08
    int nSize;                              // 0x10
    int nUnknown14;                         // 0x14
};

// Releases the memory of the first nCount blocks and clears their pointers.
// 0x000000014104EAC0
void sub_000000014104EAC0(Block_14104EAC0* pBlocks, void* pUnused, int nCount)
{
    for (int i = 0; i < nCount; ++i)
    {
        Block_14104EAC0* pBlock = &pBlocks[i];
        if (pBlock->pMemory)
        {
            sub_000000014104EA30(pBlock->pMemory, pUnused, pBlock->nSize);
            if (pBlock->pMemory)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pBlock->pMemory, 0);
                else
                    sub_00000001407E3030(pBlock->pMemory, 0);
                pBlock->pMemory = nullptr;
            }
        }
    }
}
