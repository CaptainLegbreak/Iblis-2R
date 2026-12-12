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

extern bool g_0000000141D65400;                         // 0x0000000141D65400
extern CRITICAL_SECTION g_0000000141D65408;              // 0x0000000141D65408

// 0x0000000141545AA0
long sub_0000000141545AA0()
{
    if (g_0000000141D65400)
    {
        EnterCriticalSection(&g_0000000141D65408);
        return 0;
    }
    return 0x80010002;
}
