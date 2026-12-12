typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

extern void* g_0000000141DE7528;   // 0x0000000141DE7528

// 0x00000001407EC470
void sub_00000001407EC470()
{
    if (g_0000000141DE7528)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(g_0000000141DE7528, 0);
        }
        else
        {
            sub_00000001407E3030(g_0000000141DE7528, 0);
        }
    }
    g_0000000141DE7528 = nullptr;
}
