// Allocates and builds the shared manager; reports whether it now exists.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

void* sub_00000001407E65D0(void* pMemory);   // 0x00000001407E65D0
extern void* g_0000000141DE8030;   // 0x0000000141DE8030

// 0x00000001407E8460
bool sub_00000001407E8460()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x38, 8, 0) : sub_00000001407E2F70(0x38, 8, 0);
    g_0000000141DE8030 = pMemory ? sub_00000001407E65D0(pMemory) : 0;
    if (!g_0000000141DE8030)
    {
        return false;
    }
    return true;
}
