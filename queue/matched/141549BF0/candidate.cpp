typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
extern void* g_0000000141DCC160;   // 0x0000000141DCC160

// 0x0000000141549BF0
void sub_0000000141549BF0()
{
    if (g_0000000141DCC160)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(g_0000000141DCC160, 0);
        }
        else
        {
            sub_0000000140771F10(g_0000000141DCC160, 0);
        }
        g_0000000141DCC160 = nullptr;
    }
}
