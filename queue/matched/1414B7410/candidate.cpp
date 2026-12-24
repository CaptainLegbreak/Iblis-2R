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

extern bool g_0000000141C76200;                         // 0x0000000141C76200
extern CRITICAL_SECTION g_0000000141C76230;              // 0x0000000141C76230

// 0x00000001414B7410
long sub_00000001414B7410()
{
    if (g_0000000141C76200)
    {
        EnterCriticalSection(&g_0000000141C76230);
        return 0;
    }
    return 0x80010002;
}
