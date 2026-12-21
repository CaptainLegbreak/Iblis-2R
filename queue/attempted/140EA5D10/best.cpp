typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the verified prototype names its argument as the block pointer; here it is the memory and its flags

struct Entry_140EA5D10
{
    void* pMemory;
    void* pUnused;
};
extern Entry_140EA5D10* g_0000000141E0E8E8;   // 0x0000000141E0E8E8

inline void FreeMemory_140EA5D10(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 2);
    else
        sub_00000001407E3030(pMemory, 2);
}

// Frees the 128 entries of the table and then the table itself.
// 0x0000000140EA5D10
void sub_0000000140EA5D10()
{
    if (!g_0000000141E0E8E8)
        return;
    for (unsigned long long i = 0; i < 128; ++i)
    {
        Entry_140EA5D10* pTable = g_0000000141E0E8E8;
        if (pTable[i].pMemory)
            FreeMemory_140EA5D10(pTable[i].pMemory);
        pTable[i].pMemory = nullptr;
    }
    if (g_0000000141E0E8E8)
        FreeMemory_140EA5D10(g_0000000141E0E8E8);
    g_0000000141E0E8E8 = nullptr;
}
