// Gets the lazily numbered type id (taken under the global lock from the shared counter on first use) and
// passes it with the argument to 0x140F15BE0 on the member at +8.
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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D37F30;   // 0x0000000141D37F30

struct Table_0000000140F15BE0;
bool sub_0000000140F15BE0(Table_0000000140F15BE0* pTable, unsigned int nIndex, void* pValue);   // 0x0000000140F15BE0

struct Holder_140F474E0
{
    void* pVtbl;                            // 0x00
    char tMember[8];                        // 0x08
};

// 0x0000000140F474E0
void sub_0000000140F474E0(Holder_140F474E0* pThis, void* pArg)
{
    void* pMember = pThis->tMember;
    int nTypeId = g_0000000141D37F30;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D37F30 < 0)
            g_0000000141D37F30 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
        nTypeId = g_0000000141D37F30;
    }
    sub_0000000140F15BE0((Table_0000000140F15BE0*)pMember, nTypeId, pArg);
}
