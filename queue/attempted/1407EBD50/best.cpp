struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long long SpinCount; };
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

class System_1407EBBC0;
extern System_1407EBBC0* g_0000000141DEA128;   // 0x0000000141DEA128

struct Lock_1407EBD50
{
    System_1407EBBC0* pSystem;              // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
};

extern Lock_1407EBD50* g_0000000141DEA0C0;   // 0x0000000141DEA0C0

// Creates the global lock object on the system allocator; reports whether it was created.
// 0x00000001407EBD50
bool sub_00000001407EBD50()
{
    Lock_1407EBD50* pLock;
    if (g_0000000141DE7268)
        pLock = (Lock_1407EBD50*)g_0000000141DE7268(0x50, 8, 0);
    else
        pLock = (Lock_1407EBD50*)sub_00000001407E2F70(0x50, 8, 0);
    if (!pLock)
    {
        g_0000000141DEA0C0 = pLock;
        return false;
    }
    {
        pLock->pSystem = g_0000000141DEA128;
        InitializeCriticalSectionAndSpinCount(&pLock->tSection, 0x20);
        pLock->p30 = nullptr;
        pLock->p38 = nullptr;
        pLock->p40 = nullptr;
        pLock->p48 = nullptr;
    }
    g_0000000141DEA0C0 = pLock;
    return true;
}
