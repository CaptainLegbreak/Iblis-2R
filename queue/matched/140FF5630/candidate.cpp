typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the fallback of the two-argument free hook at g_141CF8068, so it takes the hook's signature here

struct Buffers_140FF5630
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000140FF56A0(Buffers_140FF5630* pThis);   // 0x0000000140FF56A0

inline void FreeMemory_140FF5630(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Runs 0x140FF56A0 on the pair, then frees both buffers through the free hook and clears them.
// 0x0000000140FF5630
void sub_0000000140FF5630(Buffers_140FF5630* pThis)
{
    sub_0000000140FF56A0(pThis);
    if (pThis->pFirst)
    {
        FreeMemory_140FF5630(pThis->pFirst);
        pThis->pFirst = 0;
    }
    if (pThis->pSecond)
    {
        FreeMemory_140FF5630(pThis->pSecond);
        pThis->pSecond = 0;
    }
}
