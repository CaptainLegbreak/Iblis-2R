// 0x0000000140778F40: frees the two owned buffers through the installed free hook (or the default free) and clears them.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Buffers_140778F40
{
    char unk0x00[0x70];
    void* pSecond;                          // 0x70
    char unk0x90[8];
    void* pFirst;                           // 0x80
};

// 0x0000000140778F40
void sub_0000000140778F40(Buffers_140778F40* pThis)
{
    if (pThis->pFirst)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pFirst, 0);
        else
            sub_0000000140771F10(pThis->pFirst, 0);
        pThis->pFirst = nullptr;
    }
    if (pThis->pSecond)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pSecond, 0);
        else
            sub_0000000140771F10(pThis->pSecond, 0);
        pThis->pSecond = nullptr;
    }
}
