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

extern CRITICAL_SECTION g_0000000141EBB1E8;   // 0x0000000141EBB1E8

// 0x00000001415D83E0
void sub_00000001415D83E0()
{
    DeleteCriticalSection(&g_0000000141EBB1E8);
}
