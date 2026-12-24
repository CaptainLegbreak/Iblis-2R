typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Registry_000000014077E060;
Registry_000000014077E060* sub_000000014077E060(Registry_000000014077E060* pThis);   // 0x000000014077E060
void sub_000000014077E190(void* pInfo);   // 0x000000014077E190

extern long long g_0000000141D1FF98;   // 0x0000000141D1FF98
extern long long g_0000000141D1FFB0;   // 0x0000000141D1FFB0
extern long long g_0000000141D1FFA0;   // 0x0000000141D1FFA0
extern long long g_0000000141D1FFA8;   // 0x0000000141D1FFA8
extern long long g_0000000141D1FFB8;   // 0x0000000141D1FFB8
extern long long g_0000000141D1FFC0;   // 0x0000000141D1FFC0
extern unsigned int* g_0000000141D1FE88;   // 0x0000000141D1FE88

static __forceinline void HookFree(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

inline void DeleteRegistry(Registry_000000014077E060* pRegistry)
{
    if (pRegistry)
    {
        sub_000000014077E060(pRegistry);
        HookFree(pRegistry);
    }
}

// Takes a class out of the registry and deletes what it tracked.
inline void UnregisterClass(long long& pInfo, long long& pRegistry)
{
    if (pRegistry)
    {
        sub_000000014077E190((void*)pInfo);
        pInfo = 0;
        DeleteRegistry((Registry_000000014077E060*)pRegistry);
        pRegistry = 0;
    }
}

// Undoes 0x140FBC890: unregisters the three curve classes and frees the bit reversal table.
// 0x0000000140FBCB30
void sub_0000000140FBCB30()
{
    UnregisterClass(g_0000000141D1FF98, g_0000000141D1FFA0);
    UnregisterClass(g_0000000141D1FFB8, g_0000000141D1FFC0);
    UnregisterClass(g_0000000141D1FFB0, g_0000000141D1FFA8);
    if (g_0000000141D1FE88)
        HookFree(g_0000000141D1FE88);
    g_0000000141D1FE88 = nullptr;
}
