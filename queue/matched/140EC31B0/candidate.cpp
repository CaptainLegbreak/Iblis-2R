// Gets the lazily numbered type id (taken under the global lock from the shared counter on first use) and
// passes it with the argument to 0x140E918B0 on the member at +8.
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
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141DCBDF0;   // 0x0000000141DCBDF0
extern int g_0000000141CFAE94;   // 0x0000000141CFAE94
extern int g_0000000141C48D40;   // 0x0000000141C48D40

struct Table_0000000140E918B0;
bool sub_0000000140E918B0(Table_0000000140E918B0* pTable, unsigned int nIndex, void* pValue);   // 0x0000000140E918B0

struct Holder_140EC31B0
{
    void* pVtbl;                            // 0x00
    char tMember[8];                        // 0x08
};

// 0x0000000140EC31B0
void sub_0000000140EC31B0(Holder_140EC31B0* pThis, void* pArg)
{
    void* pMember = pThis->tMember;
    int nTypeId = g_0000000141C48D40;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C48D40 < 0)
            g_0000000141C48D40 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
        nTypeId = g_0000000141C48D40;
    }
    sub_0000000140E918B0((Table_0000000140E918B0*)pMember, nTypeId, pArg);
}
