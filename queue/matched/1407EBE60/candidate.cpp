// Frees the shared buffer through the free hook if one is set, and clears its size and count.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_0000000141E2A220;   // 0x0000000141E2A220
extern int g_0000000141E2A228;   // 0x0000000141E2A228
extern int g_0000000141E2A22C;   // 0x0000000141E2A22C

// 0x00000001407EBE60
void sub_00000001407EBE60()
{
    void* pBuffer = g_0000000141E2A220;
    g_0000000141E2A228 = 0;
    if (pBuffer)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pBuffer, 0);
        }
        else
        {
            sub_00000001407E3030(pBuffer, 0);
        }
        g_0000000141E2A220 = 0;
    }
    g_0000000141E2A22C = 0;
}
