typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Registry_00000001407EF180;
Registry_00000001407EF180* sub_00000001407EF180(Registry_00000001407EF180* pThis);   // 0x00000001407EF180
void sub_00000001407EF2B0(void* pInfo);   // 0x00000001407EF2B0

extern long long g_0000000141E0F1C8;   // 0x0000000141E0F1C8
extern long long g_0000000141E0F1D0;   // 0x0000000141E0F1D0
extern long long g_0000000141E0F1D8;   // 0x0000000141E0F1D8
extern long long g_0000000141E0F1E0;   // 0x0000000141E0F1E0
extern long long g_0000000141E0F1E8;   // 0x0000000141E0F1E8
extern long long g_0000000141E0F1F0;   // 0x0000000141E0F1F0
extern unsigned int* g_0000000141E0F0B8;   // 0x0000000141E0F0B8

static __forceinline void HookFree(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline void DeleteRegistry(Registry_00000001407EF180* pRegistry)
{
    if (pRegistry)
    {
        sub_00000001407EF180(pRegistry);
        HookFree(pRegistry);
    }
}

// Takes a class out of the registry and deletes what it tracked.
inline void UnregisterClass(long long& pInfo, long long& pRegistry)
{
    if (pRegistry)
    {
        sub_00000001407EF2B0((void*)pInfo);
        pInfo = 0;
        DeleteRegistry((Registry_00000001407EF180*)pRegistry);
        pRegistry = 0;
    }
}

// Undoes 0x141040B60: unregisters the three curve classes and frees the bit reversal table.
// 0x0000000141040E00
void sub_0000000141040E00()
{
    UnregisterClass(g_0000000141E0F1C8, g_0000000141E0F1D8);
    UnregisterClass(g_0000000141E0F1E8, g_0000000141E0F1F0);
    UnregisterClass(g_0000000141E0F1D0, g_0000000141E0F1E0);
    if (g_0000000141E0F0B8)
        HookFree(g_0000000141E0F0B8);
    g_0000000141E0F0B8 = nullptr;
}
