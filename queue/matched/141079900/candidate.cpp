typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the fallback of the two-argument free hook at g_141DE7278, so it takes the hook's signature here

struct Buffers_141079900
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000141079970(Buffers_141079900* pThis);   // 0x0000000141079970

inline void FreeMemory_141079900(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Runs 0x141079970 on the pair, then frees both buffers through the free hook and clears them.
// 0x0000000141079900
void sub_0000000141079900(Buffers_141079900* pThis)
{
    sub_0000000141079970(pThis);
    if (pThis->pFirst)
    {
        FreeMemory_141079900(pThis->pFirst);
        pThis->pFirst = 0;
    }
    if (pThis->pSecond)
    {
        FreeMemory_141079900(pThis->pSecond);
        pThis->pSecond = 0;
    }
}
