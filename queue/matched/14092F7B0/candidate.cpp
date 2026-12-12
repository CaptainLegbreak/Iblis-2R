typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
void* sub_00000001409B5880(void* pObject);   // 0x00000001409B5880

// 0x000000014092F7B0
void* sub_000000014092F7B0()
{
    void* pMemory;
    if (g_0000000141DE7268)
    {
        pMemory = g_0000000141DE7268(0x70, 8, 0);
    }
    else
    {
        pMemory = sub_00000001407E2F70(0x70, 8, 0);
    }
    if (pMemory)
    {
        return sub_00000001409B5880(pMemory);
    }
    return nullptr;
}
