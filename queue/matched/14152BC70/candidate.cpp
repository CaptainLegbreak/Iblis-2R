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

extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88

// 0x000000014152BC70
void sub_000000014152BC70()
{
    DeleteCriticalSection(&g_0000000141D3AF88);
}
