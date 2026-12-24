// Allocates and builds the shared manager; reports whether it now exists.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

void* sub_00000001407754B0(void* pMemory);   // 0x00000001407754B0
extern void* g_0000000141CF8E20;   // 0x0000000141CF8E20

// 0x0000000140777340
bool sub_0000000140777340()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x38, 8, 0) : sub_0000000140771E50(0x38, 8, 0);
    g_0000000141CF8E20 = pMemory ? sub_00000001407754B0(pMemory) : 0;
    if (!g_0000000141CF8E20)
    {
        return false;
    }
    return true;
}
