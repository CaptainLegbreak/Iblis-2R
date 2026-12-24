// Tears down the global lock-guarded state: frees its buffer, deletes its critical section, frees the state itself
// (each through the installed free hook, or the default free), then clears the global pointer and its count.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A critical section and the buffer kept with it.
struct Section_14077ACB0
{
    CRITICAL_SECTION tSection;              // 0x00
    void* pBuffer;                          // 0x28

    __forceinline ~Section_14077ACB0()
    {
        if (pBuffer)
        {
            FreeMemory(pBuffer);
            pBuffer = nullptr;
        }
        DeleteCriticalSection(&tSection);
    }
};

struct Registry_140EF5680
{
    void* p00;                              // 0x00
    Section_14077ACB0 tSection;             // 0x08
};

extern Registry_140EF5680* g_0000000141CFAEB8;   // 0x0000000141CFAEB8
extern int g_0000000141CFAE94;   // 0x0000000141CFAE94

// 0x000000014077ACB0
void sub_000000014077ACB0()
{
    Registry_140EF5680* pState = g_0000000141CFAEB8;
    if (pState)
    {
        pState->~Registry_140EF5680();
        FreeMemory(pState);
    }
    g_0000000141CFAEB8 = nullptr;
    g_0000000141CFAE94 = 0;
}
