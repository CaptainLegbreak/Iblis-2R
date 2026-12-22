typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_141041B70(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Item_141041B70
{
    void* pFirst;                           // 0x00
    void* p08;                              // 0x08
    void* pSecond;                          // 0x10
};

extern Item_141041B70** g_0000000141EBBCD0;   // 0x0000000141EBBCD0
// iblis: differs the list of item pointers this unit walks; other units only pass the block on
extern unsigned int g_0000000141EBBCD8;      // 0x0000000141EBBCD8
extern unsigned int g_0000000141EBBCDC;      // 0x0000000141EBBCDC

// Frees every item of the global list (its two buffers, then the item), then the list itself.
// 0x0000000141041B70
void sub_0000000141041B70()
{
    for (unsigned int i = 0; i < g_0000000141EBBCD8; ++i)
    {
        if (Item_141041B70* pItem = g_0000000141EBBCD0[i])
        {
            if (pItem->pSecond)
            {
                Free_141041B70(pItem->pSecond);
                pItem->pSecond = nullptr;
            }
            if (pItem->pFirst)
            {
                Free_141041B70(pItem->pFirst);
                pItem->pFirst = nullptr;
            }
            Free_141041B70(pItem);
        }
        g_0000000141EBBCD0[i] = nullptr;
    }
    g_0000000141EBBCD8 = 0;
    if (g_0000000141EBBCD0)
    {
        Free_141041B70(g_0000000141EBBCD0);
        g_0000000141EBBCD0 = nullptr;
    }
    g_0000000141EBBCDC = 0;
}
