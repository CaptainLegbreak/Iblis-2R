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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D33080;   // 0x0000000141D33080

typedef void (*Free_0000000140FA82B0)(void* pMemory, int nFlags);
extern Free_0000000140FA82B0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Service_140F799B0
{
    virtual void Destroy(int nFlags);
};
extern Service_140F799B0* g_0000000141E0EED8;   // 0x0000000141E0EED8

struct Registry_140F79A80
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
extern Registry_140F79A80* g_0000000141DEA0C0;   // 0x0000000141DEA0C0
// iblis: differs the registry viewed through its lock and entry table here; the create path names only its member at +8

inline unsigned int TypeId_140F79A80()
{
    if (g_0000000141D33080 < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D33080 < 0)
            g_0000000141D33080 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
    }
    return g_0000000141D33080;
}

// 0x0000000140F79A80
void sub_0000000140F79A80()
{
    if (!g_0000000141E0EED8)
        return;
    Service_140F799B0* pService = g_0000000141E0EED8;
    Registry_140F79A80* pRegistry = g_0000000141DEA0C0;
    unsigned int nTypeId = TypeId_140F79A80();
    if (pService)
        pRegistry->Remove(nTypeId, pService);
    Service_140F799B0* pOld = g_0000000141E0EED8;
    if (pOld)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
    g_0000000141E0EED8 = 0;
}
