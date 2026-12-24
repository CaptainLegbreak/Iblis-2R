typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
void* sub_0000000140942C30(void* pObject);   // 0x0000000140942C30

// 0x00000001408BDF40
void* sub_00000001408BDF40()
{
    void* pMemory;
    if (g_0000000141CF8060)
    {
        pMemory = g_0000000141CF8060(0x70, 8, 0);
    }
    else
    {
        pMemory = sub_0000000140771E50(0x70, 8, 0);
    }
    if (pMemory)
    {
        return sub_0000000140942C30(pMemory);
    }
    return nullptr;
}
