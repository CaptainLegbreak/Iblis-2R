typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
struct Item_141041B70;
extern Item_141041B70** g_0000000141EBBCD0;   // 0x0000000141EBBCD0

// 0x00000001415D8610
void sub_00000001415D8610()
{
    if ((void*)g_0000000141EBBCD0)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278((void*)g_0000000141EBBCD0, 0);
        }
        else
        {
            sub_00000001407E3030((void*)g_0000000141EBBCD0, 0);
        }
        g_0000000141EBBCD0 = (Item_141041B70**)nullptr;
    }
}
