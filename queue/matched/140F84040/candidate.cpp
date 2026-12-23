// Frees the two buffers an object owns (the one at 0x28, then the one at 0x10) through the allocator's free hook when
// one is installed, and through the default free otherwise, clearing each pointer.
struct Buffers_140F84040
{
    char unk0x00[0x10];
    void* pFirst;                           // 0x10
    char unk0x18[0x28 - 0x18];
    void* pSecond;                          // 0x28
};

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// 0x0000000140F84040
void sub_0000000140F84040(Buffers_140F84040* pBuffers)
{
    if (pBuffers->pSecond)
    {
        FreeMemory(pBuffers->pSecond);
        pBuffers->pSecond = nullptr;
    }

    if (pBuffers->pFirst)
    {
        FreeMemory(pBuffers->pFirst);
        pBuffers->pFirst = nullptr;
    }
}
