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

extern bool g_0000000141C76200;                         // 0x0000000141C76200
extern CRITICAL_SECTION g_0000000141C76208;              // 0x0000000141C76208
extern CRITICAL_SECTION g_0000000141C76230;              // 0x0000000141C76230

// 0x00000001414B74F0
void sub_00000001414B74F0()
{
    g_0000000141C76200 = false;
    DeleteCriticalSection(&g_0000000141C76208);
    DeleteCriticalSection(&g_0000000141C76230);
}
