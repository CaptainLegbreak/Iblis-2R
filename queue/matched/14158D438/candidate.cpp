typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern CRITICAL_SECTION g_0000000141D66370[];   // 0x0000000141D66370

// 0x000000014158D438
void sub_000000014158D438(int nLock)
{
    EnterCriticalSection(&g_0000000141D66370[nLock]);
}
