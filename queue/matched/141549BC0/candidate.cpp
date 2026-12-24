typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern CRITICAL_SECTION g_0000000141DCBE18;   // 0x0000000141DCBE18

// 0x0000000141549BC0
void sub_0000000141549BC0()
{
    DeleteCriticalSection(&g_0000000141DCBE18);
}
