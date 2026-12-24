typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140FBD8A0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Item_140FBD8A0
{
    void* pFirst;                           // 0x00
    void* p08;                              // 0x08
    void* pSecond;                          // 0x10
};

extern Item_140FBD8A0** g_0000000141DCC900;   // 0x0000000141DCC900
extern unsigned int g_0000000141DCC908;      // 0x0000000141DCC908
extern unsigned int g_0000000141DCC90C;      // 0x0000000141DCC90C

// Frees every item of the global list (its two buffers, then the item), then the list itself.
// 0x0000000140FBD8A0
void sub_0000000140FBD8A0()
{
    for (unsigned int i = 0; i < g_0000000141DCC908; ++i)
    {
        if (Item_140FBD8A0* pItem = g_0000000141DCC900[i])
        {
            if (pItem->pSecond)
            {
                Free_140FBD8A0(pItem->pSecond);
                pItem->pSecond = nullptr;
            }
            if (pItem->pFirst)
            {
                Free_140FBD8A0(pItem->pFirst);
                pItem->pFirst = nullptr;
            }
            Free_140FBD8A0(pItem);
        }
        g_0000000141DCC900[i] = nullptr;
    }
    g_0000000141DCC908 = 0;
    if (g_0000000141DCC900)
    {
        Free_140FBD8A0(g_0000000141DCC900);
        g_0000000141DCC900 = nullptr;
    }
    g_0000000141DCC90C = 0;
}
