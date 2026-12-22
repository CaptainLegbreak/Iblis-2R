typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern int g_0000000141D38140;   // 0x0000000141D38140
void* sub_0000000140FA2E70(void* pObject, int nValue);   // 0x0000000140FA2E70

// 0x0000000140FA2B60
void* sub_0000000140FA2B60()
{
    void* pMemory;
    if (g_0000000141DE7268)
    {
        pMemory = g_0000000141DE7268(0x140, 8, 0);
    }
    else
    {
        pMemory = sub_00000001407E2F70(0x140, 8, 0);
    }
    if (pMemory)
    {
        return sub_0000000140FA2E70(pMemory, g_0000000141D38140);
    }
    return nullptr;
}
