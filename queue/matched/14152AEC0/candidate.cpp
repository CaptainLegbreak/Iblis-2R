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

extern CRITICAL_SECTION g_0000000141D3A148;   // 0x0000000141D3A148

// 0x000000014152AEC0
void sub_000000014152AEC0()
{
    DeleteCriticalSection(&g_0000000141D3A148);
}
