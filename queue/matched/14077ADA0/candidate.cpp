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

struct sub_000000014077ADA0Strc;
extern CRITICAL_SECTION g_0000000141CFAEC0;   // 0x0000000141CFAEC0
extern bool g_0000000141CF8315;   // 0x0000000141CF8315
extern sub_000000014077ADA0Strc g_0000000141BFD068;   // 0x0000000141BFD068
void sub_000000014077B3B0(void* pTable);   // 0x000000014077B3B0

// 0x000000014077ADA0
bool sub_000000014077ADA0()
{
    InitializeCriticalSection(&g_0000000141CFAEC0);
    g_0000000141CF8315 = true;
    sub_000000014077B3B0(&g_0000000141BFD068);
    return true;
}
