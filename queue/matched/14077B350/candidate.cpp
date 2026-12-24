typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

extern void* g_0000000141CF8318;   // 0x0000000141CF8318

// 0x000000014077B350
void sub_000000014077B350()
{
    if (g_0000000141CF8318)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(g_0000000141CF8318, 0);
        }
        else
        {
            sub_0000000140771F10(g_0000000141CF8318, 0);
        }
    }
    g_0000000141CF8318 = nullptr;
}
