// 0x0000000140F76C60: frees the two owned buffers through the installed free hook (or the default free) and clears them.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Buffers_140F76C60
{
    char unk0x00[0x88];
    void* pSecond;                          // 0x88
    char unk0x90[8];
    void* pFirst;                           // 0x98
};

// 0x0000000140F76C60
void sub_0000000140F76C60(Buffers_140F76C60* pThis)
{
    if (pThis->pFirst)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pFirst, 0);
        else
            sub_00000001407E3030(pThis->pFirst, 0);
        pThis->pFirst = nullptr;
    }
    if (pThis->pSecond)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pSecond, 0);
        else
            sub_00000001407E3030(pThis->pSecond, 0);
        pThis->pSecond = nullptr;
    }
}
