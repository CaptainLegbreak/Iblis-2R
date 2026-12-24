// Frees the shared buffer through the free hook if one is set, and clears its size and count.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_0000000141D3AF70;   // 0x0000000141D3AF70
extern int g_0000000141D3AF78;   // 0x0000000141D3AF78
extern int g_0000000141D3AF7C;   // 0x0000000141D3AF7C

// 0x000000014077AD40
void sub_000000014077AD40()
{
    void* pBuffer = g_0000000141D3AF70;
    g_0000000141D3AF78 = 0;
    if (pBuffer)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pBuffer, 0);
        }
        else
        {
            sub_0000000140771F10(pBuffer, 0);
        }
        g_0000000141D3AF70 = 0;
    }
    g_0000000141D3AF7C = 0;
}
