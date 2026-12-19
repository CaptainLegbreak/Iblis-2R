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

struct sub_00000001407EBEC0Strc;
extern CRITICAL_SECTION g_0000000141DEA0D0;   // 0x0000000141DEA0D0
extern bool g_0000000141D70763;   // 0x0000000141D70763
extern sub_00000001407EBEC0Strc g_0000000141CEBBD8;   // 0x0000000141CEBBD8
void sub_00000001407EC4D0(sub_00000001407EBEC0Strc* p);   // 0x00000001407EC4D0

// 0x00000001407EBEC0
bool sub_00000001407EBEC0()
{
    InitializeCriticalSection(&g_0000000141DEA0D0);
    g_0000000141D70763 = true;
    sub_00000001407EC4D0(&g_0000000141CEBBD8);
    return true;
}
