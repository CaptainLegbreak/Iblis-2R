typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern bool g_0000000141C76200;                         // 0x0000000141C76200
extern CRITICAL_SECTION g_0000000141C76208;              // 0x0000000141C76208
extern CRITICAL_SECTION g_0000000141C76230;              // 0x0000000141C76230

// 0x00000001414B74B0
void sub_00000001414B74B0()
{
    if (!g_0000000141C76200)
    {
        InitializeCriticalSection(&g_0000000141C76208);
        InitializeCriticalSection(&g_0000000141C76230);
    }
    g_0000000141C76200 = true;
}
