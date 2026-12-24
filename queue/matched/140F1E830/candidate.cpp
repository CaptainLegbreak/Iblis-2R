typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
extern int g_0000000141C48F60;   // 0x0000000141C48F60
void* Base_140F1EB40(void* pObject, int nValue);   // 0x0000000140F1EB40

// 0x0000000140F1E830
void* sub_0000000140F1E830()
{
    void* pMemory;
    if (g_0000000141CF8060)
    {
        pMemory = g_0000000141CF8060(0x140, 8, 0);
    }
    else
    {
        pMemory = sub_0000000140771E50(0x140, 8, 0);
    }
    if (pMemory)
    {
        return Base_140F1EB40(pMemory, g_0000000141C48F60);
    }
    return nullptr;
}
