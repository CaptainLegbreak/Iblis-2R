typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
extern void* g_0000000141EBB230;   // 0x0000000141EBB230

// 0x00000001415D8350
void sub_00000001415D8350()
{
    if (g_0000000141EBB230)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(g_0000000141EBB230, 0);
        }
        else
        {
            sub_00000001407E3030(g_0000000141EBB230, 0);
        }
        g_0000000141EBB230 = nullptr;
    }
}
