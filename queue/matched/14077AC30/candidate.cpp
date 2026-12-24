struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long long SpinCount; };
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)

class System_14077AAA0;
extern System_14077AAA0* g_0000000141CFAF20;   // 0x0000000141CFAF20

// A critical section and the four empty slots kept with it.
struct Section_14077AC30
{
    CRITICAL_SECTION tSection;              // 0x00
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40

    __forceinline Section_14077AC30()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
    }
};

struct Registry_140EF5680
{
    System_14077AAA0* pSystem;              // 0x00
    Section_14077AC30 tSection;             // 0x08

    __forceinline Registry_140EF5680() : pSystem(g_0000000141CFAF20) {}
};
#include <new>

extern Registry_140EF5680* g_0000000141CFAEB8;   // 0x0000000141CFAEB8

inline void* Alloc_14077AC30(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// Creates the global lock object on the system allocator; reports whether it was created.
// 0x000000014077AC30
bool sub_000000014077AC30()
{
    void* pMemory = Alloc_14077AC30(sizeof(Registry_140EF5680), 8);
    if (pMemory)
    {
        Registry_140EF5680* pLock = new (pMemory) Registry_140EF5680;
        g_0000000141CFAEB8 = pLock;
        return pLock != nullptr;
    }
    g_0000000141CFAEB8 = static_cast<Registry_140EF5680*>(pMemory);
    return false;
}
