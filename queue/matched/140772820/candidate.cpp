typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50

// 0x0000000140772820
void* sub_0000000140772820(unsigned long long nSize)
{
    if (!nSize)
        return 0;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}
