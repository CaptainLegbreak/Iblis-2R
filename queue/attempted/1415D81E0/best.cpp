typedef void (*Free_1415D81E0)(void* pMemory, int nFlags);
extern Free_1415D81E0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
extern void* g_0000000141EBB168;   // 0x0000000141EBB168

// Exit-time release of a global block through the free hook, or the default free when none is set.
// 0x00000001415D81E0
void sub_00000001415D81E0()
{
    void* pData = g_0000000141EBB168;
    if (pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pData, 0);
        else
            sub_00000001407E3030(pData, 0);
        g_0000000141EBB168 = 0;
    }
}
