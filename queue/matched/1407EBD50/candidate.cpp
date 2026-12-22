struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long long SpinCount; };
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

class System_1407EBBC0;
extern System_1407EBBC0* g_0000000141DEA128;   // 0x0000000141DEA128

// A critical section and the four empty slots kept with it.
struct Section_1407EBD50
{
    CRITICAL_SECTION tSection;              // 0x00
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40

    __forceinline Section_1407EBD50()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
    }
};

struct Registry_140F799B0
{
    System_1407EBBC0* pSystem;              // 0x00
    Section_1407EBD50 tSection;             // 0x08

    __forceinline Registry_140F799B0() : pSystem(g_0000000141DEA128) {}
};
#include <new>

extern Registry_140F799B0* g_0000000141DEA0C0;   // 0x0000000141DEA0C0

inline void* Alloc_1407EBD50(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// Creates the global lock object on the system allocator; reports whether it was created.
// 0x00000001407EBD50
bool sub_00000001407EBD50()
{
    void* pMemory = Alloc_1407EBD50(sizeof(Registry_140F799B0), 8);
    if (pMemory)
    {
        Registry_140F799B0* pLock = new (pMemory) Registry_140F799B0;
        g_0000000141DEA0C0 = pLock;
        return pLock != nullptr;
    }
    g_0000000141DEA0C0 = static_cast<Registry_140F799B0*>(pMemory);
    return false;
}
