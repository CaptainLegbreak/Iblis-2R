typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
extern void* g_0000000141D38238;   // 0x0000000141D38238

// 0x00000001415BA030
void sub_00000001415BA030()
{
    if (g_0000000141D38238)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(g_0000000141D38238, 0);
        }
        else
        {
            sub_00000001407E3030(g_0000000141D38238, 0);
        }
        g_0000000141D38238 = nullptr;
    }
}
