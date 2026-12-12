// A dynamic initializer: a global critical section with a spin count of 32 and the pointer it guards cleared, the
// destructor registered with atexit.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BA410();   // 0x00000001415BA410
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern void* g_0000000141E2A260;   // 0x0000000141E2A260

// 0x000000014003F600
void sub_000000014003F600()
{
    InitializeCriticalSectionAndSpinCount(&g_0000000141E2A238, 0x20);
    g_0000000141E2A260 = nullptr;
    atexit(sub_00000001415BA410);
}
