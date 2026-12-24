typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
extern void* g_0000000141DCBD50;   // 0x0000000141DCBD50

// 0x0000000141549A10
void sub_0000000141549A10()
{
    if (g_0000000141DCBD50)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(g_0000000141DCBD50, 0);
        }
        else
        {
            sub_0000000140771F10(g_0000000141DCBD50, 0);
        }
        g_0000000141DCBD50 = nullptr;
    }
}
