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

extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0

// 0x00000001415D8330
void sub_00000001415D8330()
{
    DeleteCriticalSection(&g_0000000141EBB1C0);
}
