typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the verified prototype names its argument as the block pointer; here it is the memory and its flags

struct Entry_140E21A40
{
    void* pMemory;
    void* pUnused;
};
extern Entry_140E21A40* g_0000000141D1F6C0;   // 0x0000000141D1F6C0

inline void FreeMemory_140E21A40(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 2);
    else
        sub_0000000140771F10(pMemory, 2);
}

// Frees the 128 entries of the table and then the table itself.
// 0x0000000140E21A40
void sub_0000000140E21A40()
{
    if (!g_0000000141D1F6C0)
        return;
    for (unsigned long long i = 0; i < 128; ++i)
    {
        Entry_140E21A40* pTable = g_0000000141D1F6C0;
        if (pTable[i].pMemory)
            FreeMemory_140E21A40(pTable[i].pMemory);
        pTable[i].pMemory = nullptr;
    }
    if (g_0000000141D1F6C0)
        FreeMemory_140E21A40(g_0000000141D1F6C0);
    g_0000000141D1F6C0 = nullptr;
}
