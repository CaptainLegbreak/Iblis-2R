// Unregisters the global service object from the registry under its lazily numbered type id, then destroys and
// frees it and clears the global.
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
extern int g_0000000141C43E60;   // 0x0000000141C43E60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Service_140EF5680
{
    virtual void Destroy(int nFlags);
};
extern Service_140EF5680* g_0000000141D1FCA8;   // 0x0000000141D1FCA8

struct Registry_140EF5680
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    void** ppEntries;                       // 0x30
    unsigned int nEntries;                  // 0x38

    void Remove(unsigned int nTypeId, void* pEntry)
    {
        EnterCriticalSection(&tLock);
        if (nTypeId < nEntries && ppEntries[nTypeId] == pEntry)
            ppEntries[nTypeId] = 0;
        LeaveCriticalSection(&tLock);
    }
};
extern Registry_140EF5680* g_0000000141CFAEB8;   // 0x0000000141CFAEB8

inline unsigned int TypeId_140EF5750()
{
    if (g_0000000141C43E60 < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C43E60 < 0)
            g_0000000141C43E60 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
    }
    return g_0000000141C43E60;
}

// 0x0000000140EF5750
void sub_0000000140EF5750()
{
    if (!g_0000000141D1FCA8)
        return;
    Service_140EF5680* pService = g_0000000141D1FCA8;
    Registry_140EF5680* pRegistry = g_0000000141CFAEB8;
    unsigned int nTypeId = TypeId_140EF5750();
    if (pService)
        pRegistry->Remove(nTypeId, pService);
    Service_140EF5680* pOld = g_0000000141D1FCA8;
    if (pOld)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
    g_0000000141D1FCA8 = 0;
}
